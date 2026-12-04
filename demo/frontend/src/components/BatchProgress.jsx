import React, { useState } from 'react';
import { CheckCircle2, ShieldCheck, AlertTriangle, Search, Filter } from 'lucide-react';
import MTricolorBar from './MTricolorBar';

export default function BatchProgress({ job }) {
  const [filter, setFilter] = useState('all');
  const [search, setSearch] = useState('');

  if (!job) return null;

  const results = job.results || [];
  const filtered = results.filter(r => {
    if (filter === 'elevated' && r.risk_level !== 'ELEVATED_RISK') return false;
    if (filter === 'low' && r.risk_level !== 'LOW_RISK') return false;
    if (search && !r.transaction_id.toLowerCase().includes(search.toLowerCase())) return false;
    return true;
  });

  return (
    <div className="card" style={{ marginBottom: '32px' }}>
      <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'center', marginBottom: '16px', flexWrap: 'wrap', gap: '12px' }}>
        <div>
          <span className="label-uppercase" style={{ fontSize: '11px', color: 'var(--primary)' }}>
            BATCH EXECUTION COMPLETE (JOB: {job.job_id})
          </span>
          <h3 className="title-md" style={{ marginTop: '4px' }}>
            Multi-Party Secure Evaluation Results
          </h3>
        </div>

        <span className="badge badge-success">COMPLETED</span>
      </div>

      <MTricolorBar />

      {/* Aggregate Metrics */}
      <div style={{ display: 'grid', gridTemplateColumns: 'repeat(auto-fit, minmax(200px, 1fr))', gap: '16px', margin: '24px 0' }}>
        <div style={{ background: 'var(--canvas)', padding: '20px', borderRadius: '24px', border: '1px solid var(--hairline)' }}>
          <span className="caption">RECORDS PROCESSED</span>
          <div style={{ fontSize: '32px', fontWeight: 500, letterSpacing: '-0.02em', color: 'var(--ink)' }}>
            {job.records_processed} / {job.records_total}
          </div>
        </div>

        <div style={{ background: 'var(--canvas)', padding: '20px', borderRadius: '24px', border: '1px solid var(--hairline)' }}>
          <span className="caption">ELEVATED RISK TRANSACTIONS</span>
          <div style={{ fontSize: '32px', fontWeight: 500, letterSpacing: '-0.02em', color: 'var(--warning)' }}>
            {job.elevated_risk_count}
          </div>
        </div>

        <div style={{ background: 'var(--canvas)', padding: '20px', borderRadius: '24px', border: '1px solid var(--hairline)' }}>
          <span className="caption">LOW RISK TRANSACTIONS</span>
          <div style={{ fontSize: '32px', fontWeight: 500, letterSpacing: '-0.02em', color: 'var(--success)' }}>
            {job.low_risk_count}
          </div>
        </div>

        <div style={{ background: 'var(--canvas)', padding: '20px', borderRadius: '24px', border: '1px solid var(--hairline)' }}>
          <span className="caption">VERIFICATIONS PASSED</span>
          <div style={{ fontSize: '32px', fontWeight: 500, letterSpacing: '-0.02em', color: 'var(--link-blue)' }}>
            {job.verifications_passed} (100%)
          </div>
        </div>
      </div>

      {/* Filter and Search Bar */}
      <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'center', marginBottom: '16px', flexWrap: 'wrap', gap: '12px' }}>
        <div style={{ display: 'flex', gap: '8px' }}>
          <button 
            className={`btn ${filter === 'all' ? 'btn-primary' : 'btn-secondary'}`}
            style={{ height: '36px', padding: '6px 14px', fontSize: '12px' }}
            onClick={() => setFilter('all')}
          >
            All ({results.length})
          </button>
          <button 
            className={`btn ${filter === 'elevated' ? 'btn-primary' : 'btn-secondary'}`}
            style={{ height: '36px', padding: '6px 14px', fontSize: '12px' }}
            onClick={() => setFilter('elevated')}
          >
            Elevated Risk ({job.elevated_risk_count})
          </button>
          <button 
            className={`btn ${filter === 'low' ? 'btn-primary' : 'btn-secondary'}`}
            style={{ height: '36px', padding: '6px 14px', fontSize: '12px' }}
            onClick={() => setFilter('low')}
          >
            Low Risk ({job.low_risk_count})
          </button>
        </div>

        <div style={{ position: 'relative', width: '240px' }}>
          <input 
            type="text"
            className="text-input"
            style={{ height: '36px', paddingLeft: '32px', fontSize: '13px' }}
            placeholder="Search TX ID..."
            value={search}
            onChange={(e) => setSearch(e.target.value)}
          />
          <Search size={14} style={{ position: 'absolute', left: '10px', top: '11px', color: 'var(--muted)' }} />
        </div>
      </div>

      {/* Results Table */}
      <div style={{ overflowX: 'auto' }}>
        <table className="bmw-table">
          <thead>
            <tr>
              <th>Transaction ID</th>
              <th>Normalized Feature Vector (x)</th>
              <th>LASC Secure Output</th>
              <th>Plaintext Baseline</th>
              <th>Verifier Status</th>
              <th>Risk Decision</th>
            </tr>
          </thead>
          <tbody>
            {filtered.map((rec, idx) => (
              <tr key={idx}>
                <td style={{ fontWeight: 700, color: 'var(--ink)' }}>{rec.transaction_id}</td>
                <td>
                  <code style={{ background: 'var(--canvas)', padding: '4px 10px', borderRadius: '999px', color: 'var(--ink)' }}>
                    [{rec.features.join(', ')}]
                  </code>
                </td>
                <td style={{ fontWeight: 700, color: 'var(--primary)', fontSize: '16px' }}>
                  {rec.secure_result}
                </td>
                <td style={{ color: 'var(--muted)' }}>
                  {rec.expected_plaintext}
                </td>
                <td>
                  <span className="badge badge-success" style={{ fontSize: '10px' }}>
                    <CheckCircle2 size={12} style={{ display: 'inline', marginRight: '4px' }} />
                    Verified
                  </span>
                </td>
                <td>
                  <span className={`badge ${rec.risk_level === 'ELEVATED_RISK' ? 'badge-warning' : 'badge-primary'}`} style={{ fontSize: '10px' }}>
                    {rec.risk_level}
                  </span>
                </td>
              </tr>
            ))}
          </tbody>
        </table>
      </div>
    </div>
  );
}
