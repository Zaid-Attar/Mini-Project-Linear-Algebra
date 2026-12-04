import React from 'react';
import { AlertCircle } from 'lucide-react';

export default function ValidationErrors({ errors }) {
  if (!errors || errors.length === 0) return null;

  return (
    <div className="card" style={{ marginBottom: '24px', borderColor: 'var(--error)' }}>
      <div style={{ display: 'flex', alignItems: 'center', gap: '8px', marginBottom: '16px', color: 'var(--error)' }}>
        <AlertCircle size={20} />
        <h3 className="title-sm" style={{ color: 'var(--error)' }}>
          REJECTED RECORDS &amp; VALIDATION ERRORS ({errors.length})
        </h3>
      </div>

      <p className="body-sm" style={{ marginBottom: '16px', color: 'var(--muted)' }}>
        The backend authoritative parser rejected the following records due to schema or domain rule violations. Valid records can still be processed.
      </p>

      <table className="bmw-table">
        <thead>
          <tr>
            <th>Row / Record</th>
            <th>Violating Field</th>
            <th>Error Diagnostic</th>
          </tr>
        </thead>
        <tbody>
          {errors.map((err, idx) => (
            <tr key={idx}>
              <td style={{ fontWeight: 700, color: 'var(--ink)' }}>Row {err.record}</td>
              <td><code style={{ background: 'var(--canvas)', padding: '4px 10px', borderRadius: '999px', color: 'var(--ink)' }}>{err.field}</code></td>
              <td style={{ color: 'var(--error)' }}>{err.message}</td>
            </tr>
          ))}
        </tbody>
      </table>
    </div>
  );
}
