// Centralized API Client for LASC C++ REST Backend

const REQUEST_TIMEOUT_MS = 65000; // Tolerate Render Free cold starts (~30-60s)

function normalizeBackendRoot(rawUrl) {
  if (!rawUrl || typeof rawUrl !== 'string') return '';
  let trimmed = rawUrl.trim();
  while (trimmed.endsWith('/')) {
    trimmed = trimmed.slice(0, -1);
  }
  if (trimmed.endsWith('/api/v1')) {
    trimmed = trimmed.slice(0, -'/api/v1'.length);
  }
  return trimmed;
}

export const BACKEND_ROOT = normalizeBackendRoot(import.meta.env.VITE_API_URL);
const API_BASE = BACKEND_ROOT ? `${BACKEND_ROOT}/api/v1` : '/api/v1';

async function handleResponse(res) {
  const contentType = res.headers.get('content-type') || '';
  const isJson = contentType.includes('application/json');

  if (!res.ok) {
    let errMessage = `Backend request failed (HTTP ${res.status})`;
    if (isJson) {
      try {
        const errJson = await res.json();
        if (errJson && errJson.error) {
          errMessage = errJson.error;
        }
      } catch (_) {}
    } else if (res.status === 502 || res.status === 503 || res.status === 504) {
      errMessage =
        'The computation backend is temporarily unavailable or waking up from sleep. Please wait a few seconds and retry.';
    }
    throw new Error(errMessage);
  }

  if (!isJson) {
    throw new Error(
      'Received a non-JSON response from the API endpoint. Verify VITE_API_URL points to the deployed LASC backend.'
    );
  }

  try {
    return await res.json();
  } catch (_) {
    throw new Error('Failed to parse JSON response from the backend.');
  }
}

async function apiFetch(url, options = {}) {
  const controller = new AbortController();
  const timeoutId = setTimeout(() => controller.abort(), REQUEST_TIMEOUT_MS);

  try {
    const res = await fetch(url, {
      ...options,
      signal: controller.signal,
    });
    return await handleResponse(res);
  } catch (err) {
    if (err && err.name === 'AbortError') {
      throw new Error(
        'Request timed out while waiting for the backend. If the free-tier server was sleeping, it may still be waking up — please try again.'
      );
    }
    if (err instanceof TypeError) {
      throw new Error(
        'Cannot reach the LASC computation backend. If deployed on a free tier, the service may be cold-starting (30–60s) or unreachable.'
      );
    }
    throw err;
  } finally {
    clearTimeout(timeoutId);
  }
}

export const api = {
  // 0a. Lightweight Root Health check (Render health path)
  async rootHealth() {
    const url = BACKEND_ROOT ? `${BACKEND_ROOT}/health` : '/health';
    return apiFetch(url);
  },

  // 0b. API Health check
  async health() {
    return apiFetch(`${API_BASE}/health`);
  },

  // 0c. List Sessions & Dashboard Metrics
  async listSessions() {
    return apiFetch(`${API_BASE}/sessions`);
  },

  // 1. Create Session
  async createSession({ label, participant_count = 3, computation = 'private_inner_product' }) {
    return apiFetch(`${API_BASE}/sessions`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ label, participant_count, computation }),
    });
  },

  // 2. Join Session
  async joinSession(sessionId, joinCode, participantLabel) {
    const url = sessionId ? `${API_BASE}/sessions/${sessionId}/join` : `${API_BASE}/sessions/join`;
    return apiFetch(url, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ join_code: joinCode, participant_label: participantLabel }),
    });
  },

  // 3. Get Session Status
  async getSession(sessionId) {
    return apiFetch(`${API_BASE}/sessions/${sessionId}`);
  },

  // 4. Submit Local Transaction
  async submitTransaction(sessionId, participantId, txData) {
    return apiFetch(`${API_BASE}/sessions/${sessionId}/participants/${participantId}/input`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ transaction: txData }),
    });
  },

  // 5. Submit Private Vector (e.g. weights)
  async submitVector(sessionId, participantId, vector) {
    return apiFetch(`${API_BASE}/sessions/${sessionId}/participants/${participantId}/input`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ vector }),
    });
  },

  // 6. Run Secure Computation
  async compute(sessionId) {
    return apiFetch(`${API_BASE}/sessions/${sessionId}/compute`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ computation: 'private_inner_product' }),
    });
  },

  // 7. Get Result
  async getResult(sessionId) {
    return apiFetch(`${API_BASE}/sessions/${sessionId}/result`);
  },

  // 8. Close Session
  async closeSession(sessionId) {
    return apiFetch(`${API_BASE}/sessions/${sessionId}/close`, {
      method: 'POST',
    });
  },

  // 9. Upload File (CSV / JSON)
  async uploadFile(sessionId, participantId, file) {
    const formData = new FormData();
    formData.append('file', file);
    return apiFetch(`${API_BASE}/sessions/${sessionId}/participants/${participantId}/uploads`, {
      method: 'POST',
      body: formData,
    });
  },

  // 10. Get Upload Status
  async getUploadStatus(uploadId) {
    return apiFetch(`${API_BASE}/uploads/${uploadId}`);
  },

  // 11. Confirm Batch Job
  async confirmBatchJob(sessionId, uploadId, weights = [2, 3, 5]) {
    return apiFetch(`${API_BASE}/sessions/${sessionId}/uploads/${uploadId}/confirm`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ weights }),
    });
  },

  // 12. Get Batch Job
  async getBatchJob(jobId) {
    return apiFetch(`${API_BASE}/jobs/${jobId}`);
  },

  // 13. Negative Test (Verifier Mismatch Detection)
  async testVerifierMismatch() {
    return apiFetch(`${API_BASE}/test/verifier-mismatch`);
  },
};
