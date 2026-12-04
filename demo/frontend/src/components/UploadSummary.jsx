import React from 'react';
import { CheckCircle, AlertTriangle, XCircle, ArrowRight } from 'lucide-react';

export default function UploadSummary({ report, onConfirmBatch, processing }) {
  if (!report) return null;

  const isSuccess = report.records_rejected === 0 && report.records_accepted > 0;
  const hasErrors = report.records_rejected > 0;

  return (
    <div className="card" style={{ marginBottom: '24px' }}>
      <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'center', marginBottom: '16px' }}>
        <div>
          <span className="label-uppercase" style={{ fontSize: '11px', color: 'var(--muted)' }}>
            BACKEND VALIDATION REPORT (UPLOAD ID: {report.upload_id})
          </span>
          <h3 className="title-md" style={{ marginTop: '4px' }}>Authoritative Verification Summary</h3>
        </div>

        <span className={`badge ${isSuccess ? 'badge-success' : hasErrors ? 'badge-warning' : 'badge-error'}`}>
          {report.status.toUpperCase()}
        </span>
      </div>

      <div style={{ display: 'grid', gridTemplateColumns: 'repeat(auto-fit, minmax(200px, 1fr))', gap: '16px', marginBottom: '24px' }}>
        <div style={{ background: 'var(--canvas)', padding: '20px', borderRadius: '24px', border: '1px solid var(--hairline)' }}>
          <span className="caption">RECORDS RECEIVED</span>
          <div style={{ fontSize: '32px', fontWeight: 500, letterSpacing: '-0.02em', color: 'var(--ink)' }}>{report.records_received}</div>
        </div>

        <div style={{ background: 'var(--canvas)', padding: '20px', borderRadius: '24px', border: '1px solid var(--hairline)' }}>
          <span className="caption">ACCEPTED &amp; ENCODED</span>
          <div style={{ fontSize: '32px', fontWeight: 500, letterSpacing: '-0.02em', color: 'var(--success)' }}>{report.records_accepted}</div>
        </div>

        <div style={{ background: 'var(--canvas)', padding: '20px', borderRadius: '24px', border: '1px solid var(--hairline)' }}>
          <span className="caption">REJECTED (INVALID DATA)</span>
          <div style={{ fontSize: '32px', fontWeight: 500, letterSpacing: '-0.02em', color: hasErrors ? 'var(--error)' : 'var(--muted)' }}>{report.records_rejected}</div>
        </div>

        <div style={{ background: 'var(--canvas)', padding: '20px', borderRadius: '24px', border: '1px solid var(--hairline)' }}>
          <span className="caption">ENCODING TARGET</span>
          <div style={{ fontSize: '20px', fontWeight: 500, letterSpacing: '-0.02em', color: 'var(--ink)', marginTop: '8px' }}>Normalized (3D) Vector</div>
        </div>
      </div>

      {report.records_accepted > 0 && (
        <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'center', paddingTop: '16px', borderTop: '1px solid var(--hairline)', flexWrap: 'wrap', gap: '16px' }}>
          <p className="body-sm" style={{ color: 'var(--body)' }}>
            {report.records_accepted} valid transaction vectors ready for multi-party secure inner product against Bank B private weights.
          </p>

          <button
            onClick={onConfirmBatch}
            disabled={processing}
            className="btn btn-primary"
          >
            {processing ? 'Processing Secure Batch...' : 'Confirm & Run Secure Batch Computation'}
            <ArrowRight size={16} />
          </button>
        </div>
      )}
    </div>
  );
}
