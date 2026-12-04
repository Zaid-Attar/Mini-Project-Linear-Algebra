import React, { useState } from 'react';
import { ArrowRight, AlertTriangle, ShieldCheck, Users } from 'lucide-react';
import MTricolorBar from '../components/MTricolorBar';

export default function CreateSessionPage({ onCreateSession, onNavigate }) {
  const [label, setLabel] = useState('Cross-Bank Fraud Risk Collaboration');
  const [participantCount, setParticipantCount] = useState(3);
  const [computation, setComputation] = useState('private_inner_product');
  const [loading, setLoading] = useState(false);
  const [error, setError] = useState('');

  const countNum = parseInt(participantCount, 10);
  const previewSlots = Array.from({ length: countNum }, (_, i) => String.fromCharCode(65 + i));

  const handleSubmit = async (e) => {
    e.preventDefault();
    setError('');
    setLoading(true);
    try {
      await onCreateSession({
        label,
        participant_count: countNum,
        computation,
      });
    } catch (err) {
      setError(err.message);
    } finally {
      setLoading(false);
    }
  };

  return (
    <div className="section-padding">
      <div className="container" style={{ maxWidth: '800px' }}>
        <div style={{ marginBottom: '32px' }}>
          <span className="label-uppercase" style={{ color: 'var(--primary)' }}>INITIALIZE COLLABORATION</span>
          <h1 className="display-md" style={{ marginTop: '8px', marginBottom: '12px' }}>
            Create Multi-Bank Session
          </h1>
          <p className="body-md" style={{ color: 'var(--muted)' }}>
            Establish a privacy-preserving financial evaluation session across participating institutions.
          </p>
        </div>

        <MTricolorBar />

        <div className="card" style={{ marginTop: '32px' }}>
          <form onSubmit={handleSubmit}>
            {error && (
              <div style={{ padding: '14px 20px', backgroundColor: 'rgba(200, 30, 30, 0.08)', border: '1px solid rgba(200, 30, 30, 0.25)', borderRadius: '20px', marginBottom: '24px', color: 'var(--error)', fontSize: '14px', display: 'flex', alignItems: 'center', gap: '8px' }}>
                <AlertTriangle size={18} />
                {error}
              </div>
            )}

            <div style={{ marginBottom: '24px' }}>
              <label className="label-uppercase" style={{ display: 'block', marginBottom: '8px' }}>
                Session Name
              </label>
              <input 
                type="text"
                className="text-input"
                value={label}
                onChange={(e) => setLabel(e.target.value)}
                placeholder="e.g. Cross-Bank Fraud Risk Collaboration"
                required
              />
              <span className="caption" style={{ marginTop: '4px', display: 'block' }}>
                Descriptive name displayed to all participating institutions
              </span>
            </div>

            <div style={{ display: 'grid', gridTemplateColumns: 'repeat(auto-fit, minmax(260px, 1fr))', gap: '20px', marginBottom: '24px' }}>
              <div>
                <label className="label-uppercase" style={{ display: 'block', marginBottom: '8px' }}>
                  Number of Participating Banks
                </label>
                <select 
                  className="select-input"
                  value={participantCount}
                  onChange={(e) => setParticipantCount(parseInt(e.target.value, 10))}
                >
                  <option value={2}>2 Banks (Bank A + Bank B)</option>
                  <option value={3}>3 Banks (Bank A + Bank B + Bank C — Recommended)</option>
                  <option value={4}>4 Banks (Extended Consortium)</option>
                  <option value={5}>5 Banks (Regional Clearing Group)</option>
                  <option value={6}>6 Banks (Multi-Party Ring)</option>
                  <option value={7}>7 Banks (Extended Ring)</option>
                  <option value={8}>8 Banks (Federated Network)</option>
                  <option value={9}>9 Banks (Federated Network)</option>
                  <option value={10}>10 Banks (Institutional Consortium)</option>
                </select>
                <span className="caption" style={{ marginTop: '4px', display: 'block' }}>
                  Configurable range: 2 to 10 independent participating institutions
                </span>
              </div>

              <div>
                <label className="label-uppercase" style={{ display: 'block', marginBottom: '8px' }}>
                  Computation Type
                </label>
                <select 
                  className="select-input"
                  value={computation}
                  onChange={(e) => setComputation(e.target.value)}
                >
                  <option value="private_inner_product">Private Inner Product &lt;x, w&gt; (Fraud Risk Scoring)</option>
                  <option value="secure_addition">Secure Addition (x + y)</option>
                </select>
                <span className="caption" style={{ marginTop: '4px', display: 'block' }}>
                  Cryptographic routine executed across participating nodes
                </span>
              </div>
            </div>

            {/* Participating Bank Slots Preview */}
            <div style={{ backgroundColor: 'var(--canvas)', padding: '24px', borderRadius: '24px', border: '1px solid var(--hairline)', marginBottom: '24px' }}>
              <div style={{ display: 'flex', alignItems: 'center', justifyContent: 'space-between', marginBottom: '14px', flexWrap: 'wrap', gap: '8px' }}>
                <span className="label-uppercase" style={{ fontSize: '12px', color: 'var(--muted)' }}>
                  PARTICIPATING INSTITUTION SLOTS ({countNum} BANKS)
                </span>
                <span className="badge badge-primary" style={{ fontSize: '11px' }}>
                  Dynamic Participant Allocation
                </span>
              </div>
              <div style={{ display: 'flex', gap: '8px', flexWrap: 'wrap' }}>
                {previewSlots.map((letter, idx) => (
                  <div 
                    key={letter}
                    style={{
                      padding: '8px 16px',
                      borderRadius: '999px',
                      background: idx === 0 ? 'var(--ink)' : 'var(--surface-white)',
                      color: idx === 0 ? 'var(--canvas)' : 'var(--ink)',
                      border: idx === 0 ? '1.5px solid var(--ink)' : '1px solid var(--hairline-strong)',
                      fontSize: '12px',
                      fontWeight: 700,
                      display: 'flex',
                      alignItems: 'center',
                      gap: '6px'
                    }}
                  >
                    <span>Bank {letter}</span>
                    <span style={{ fontSize: '10px', opacity: 0.8, fontWeight: 450 }}>
                      {idx === 0 ? '(Coordinator)' : idx === 1 ? '(Co-Party)' : '(Participant)'}
                    </span>
                  </div>
                ))}
              </div>
              <p className="caption" style={{ marginTop: '12px', color: 'var(--muted)' }}>
                Each participant will connect using the generated join code and receive an isolated cryptographic token.
              </p>
            </div>

            <div style={{ backgroundColor: 'var(--canvas)', padding: '24px', borderRadius: '24px', border: '1px solid var(--hairline)', marginBottom: '32px' }}>
              <h4 className="title-sm" style={{ marginBottom: '8px' }}>SESSION COORDINATOR ROLE</h4>
              <p className="body-sm" style={{ color: 'var(--body)' }}>
                Creating this session will assign your current workspace as <strong>Bank A (Session Coordinator)</strong> and generate a secure 6-character invitation code for the other {countNum - 1} participating banks.
              </p>
            </div>

            <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'center', flexWrap: 'wrap', gap: '16px' }}>
              <button 
                type="button" 
                onClick={() => onNavigate('home')} 
                className="btn btn-secondary"
              >
                Cancel
              </button>

              <button 
                type="submit" 
                className="btn btn-primary"
                disabled={loading}
              >
                {loading ? 'Initializing Session...' : 'Create Session & Open Workspace'}
                <ArrowRight size={16} />
              </button>
            </div>
          </form>
        </div>
      </div>
    </div>
  );
}
