import React, { useState } from 'react';
import { ArrowRight, FileText, Database, ShieldCheck } from 'lucide-react';
import MTricolorBar from '../components/MTricolorBar';
import FileUploadPanel from '../components/FileUploadPanel';
import UploadSummary from '../components/UploadSummary';
import ValidationErrors from '../components/ValidationErrors';
import BatchProgress from '../components/BatchProgress';
import { api } from '../api/client';

export default function UploadPage({ session, participantId }) {
  const [loading, setLoading] = useState(false);
  const [processing, setProcessing] = useState(false);
  const [report, setReport] = useState(null);
  const [job, setJob] = useState(null);
  const [error, setError] = useState('');

  const currentSessionId = session ? session.session_id : 'sess_default_batch';
  const currentParticipantId = participantId || 'A';

  const handleUpload = async (file) => {
    setError('');
    setLoading(true);
    setJob(null);
    try {
      const resp = await api.uploadFile(currentSessionId, currentParticipantId, file);
      setReport(resp);
    } catch (err) {
      setError(err.message);
    } finally {
      setLoading(false);
    }
  };

  const handleConfirmBatch = async () => {
    if (!report || !report.upload_id) return;
    setError('');
    setProcessing(true);
    try {
      const resp = await api.confirmBatchJob(currentSessionId, report.upload_id, [2, 3, 5]);
      // Fetch full job details
      const jobData = await api.getBatchJob(resp.job_id);
      setJob(jobData);
    } catch (err) {
      setError(err.message);
    } finally {
      setProcessing(false);
    }
  };

  return (
    <div className="section-padding">
      <div className="container">
        <div style={{ marginBottom: '32px' }}>
          <span className="label-uppercase" style={{ color: 'var(--primary)' }}>LARGE-SCALE DATASET INGESTION</span>
          <h1 className="display-md" style={{ marginTop: '8px', marginBottom: '12px' }}>
            Batch Transaction Processing (CSV / JSON)
          </h1>
          <p className="body-md" style={{ color: 'var(--muted)', maxWidth: '800px' }}>
            Demonstrates bounded batch ingestion of synthetic transaction records. The C++ backend authoritative parser validates required fields, formats, and non-negative constraints before running LASC Beaver-triple inner products.
          </p>
        </div>

        <MTricolorBar />

        <div style={{ marginTop: '32px' }}>
          {error && (
            <div style={{ padding: '14px 20px', backgroundColor: 'rgba(200, 30, 30, 0.08)', border: '1px solid rgba(200, 30, 30, 0.25)', borderRadius: '20px', marginBottom: '24px', color: 'var(--error)', fontSize: '14px' }}>
              {error}
            </div>
          )}

          {/* Upload Panel */}
          <FileUploadPanel onUpload={handleUpload} loading={loading} />

          {/* Validation Summary */}
          {report && (
            <UploadSummary 
              report={report} 
              onConfirmBatch={handleConfirmBatch}
              processing={processing}
            />
          )}

          {/* Row-Specific Validation Errors */}
          {report && report.errors && report.errors.length > 0 && (
            <ValidationErrors errors={report.errors} />
          )}

          {/* Computed Batch Results */}
          {job && (
            <BatchProgress job={job} />
          )}
        </div>
      </div>
    </div>
  );
}
