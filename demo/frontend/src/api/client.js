// API Client for LASC C++ REST Backend

const API_BASE = '/api/v1';

async function handleResponse(res) {
  if (!res.ok) {
    let errMessage = `HTTP error ${res.status}`;
    try {
      const errJson = await res.json();
      if (errJson.error) errMessage = errJson.error;
    } catch (_) {}
    throw new Error(errMessage);
  }
  return res.json();
}

export const api = {
  // 0. Health check
  async health() {
    const res = await fetch(`${API_BASE}/health`);
    return handleResponse(res);
  },

  // 0b. List Sessions & Dashboard Metrics
  async listSessions() {
    const res = await fetch(`${API_BASE}/sessions`);
    return handleResponse(res);
  },

  // 1. Create Session
  async createSession({ label, participant_count = 3, computation = 'private_inner_product' }) {
    const res = await fetch(`${API_BASE}/sessions`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ label, participant_count, computation }),
    });
    return handleResponse(res);
  },

  // 2. Join Session
  async joinSession(sessionId, joinCode, participantLabel) {
    const url = sessionId ? `${API_BASE}/sessions/${sessionId}/join` : `${API_BASE}/sessions/join`;
    const res = await fetch(url, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ join_code: joinCode, participant_label: participantLabel }),
    });
    return handleResponse(res);
  },

  // 3. Get Session Status
  async getSession(sessionId) {
    const res = await fetch(`${API_BASE}/sessions/${sessionId}`);
    return handleResponse(res);
  },

  // 4. Submit Local Transaction
  async submitTransaction(sessionId, participantId, txData) {
    const res = await fetch(`${API_BASE}/sessions/${sessionId}/participants/${participantId}/input`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ transaction: txData }),
    });
    return handleResponse(res);
  },

  // 5. Submit Private Vector (e.g. weights)
  async submitVector(sessionId, participantId, vector) {
    const res = await fetch(`${API_BASE}/sessions/${sessionId}/participants/${participantId}/input`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ vector }),
    });
    return handleResponse(res);
  },

  // 6. Run Secure Computation
  async compute(sessionId) {
    const res = await fetch(`${API_BASE}/sessions/${sessionId}/compute`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ computation: 'private_inner_product' }),
    });
    return handleResponse(res);
  },

  // 7. Get Result
  async getResult(sessionId) {
    const res = await fetch(`${API_BASE}/sessions/${sessionId}/result`);
    return handleResponse(res);
  },

  // 8. Close Session
  async closeSession(sessionId) {
    const res = await fetch(`${API_BASE}/sessions/${sessionId}/close`, {
      method: 'POST',
    });
    return handleResponse(res);
  },

  // 9. Upload File (CSV / JSON)
  async uploadFile(sessionId, participantId, file) {
    const formData = new FormData();
    formData.append('file', file);
    const res = await fetch(`${API_BASE}/sessions/${sessionId}/participants/${participantId}/uploads`, {
      method: 'POST',
      body: formData,
    });
    return handleResponse(res);
  },

  // 10. Get Upload Status
  async getUploadStatus(uploadId) {
    const res = await fetch(`${API_BASE}/uploads/${uploadId}`);
    return handleResponse(res);
  },

  // 11. Confirm Batch Job
  async confirmBatchJob(sessionId, uploadId, weights = [2, 3, 5]) {
    const res = await fetch(`${API_BASE}/sessions/${sessionId}/uploads/${uploadId}/confirm`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ weights }),
    });
    return handleResponse(res);
  },

  // 12. Get Batch Job
  async getBatchJob(jobId) {
    const res = await fetch(`${API_BASE}/jobs/${jobId}`);
    return handleResponse(res);
  },

  // 13. Negative Test (Verifier Mismatch Detection)
  async testVerifierMismatch() {
    const res = await fetch(`${API_BASE}/test/verifier-mismatch`);
    return handleResponse(res);
  },
};
