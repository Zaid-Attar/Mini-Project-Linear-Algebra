import React, { useState } from 'react';
import { ArrowRight, AlertTriangle, Shield, Check } from 'lucide-react';
import MTricolorBar from '../components/MTricolorBar';

export default function CreateSessionPage({ onCreateSession, onNavigate }) {
  const [label, setLabel] = useState('Cross-Bank Fraud Risk Demo');
  const [participantCount, setParticipantCount] = useState(3);
  const [computation, setComputation] = useState('private_inner_product');
  const [fieldModulus, setFieldModulus] = useState(97);
  const [loading, setLoading] = useState(false);
  const [error, setError] = useState('');

  const handleSubmit = async (e) => {
    e.preventDefault();
    setError('');
    setLoading(true);
    try {
      await onCreateSession({
        label,
        participant_count: parseInt(participantCount, 10),
        computation,
        field_modulus: parseInt(fieldModulus, 10),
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
          <span className="label-uppercase" style={{ color: 'var(--primary)' }}>INITIALIZE PROTOCOL</span>
          <h1 className="display-md" style={{ marginTop: '8px', marginBottom: '12px' }}>
            Create Multi-Bank Demo Session
          </h1>
          <p className="body-md" style={{ color: 'var(--muted)' }}>
            Configure protocol parameters, party count, and finite-field constraints for cross-bank computation.
          </p>
        </div>

        <MTricolorBar />

        <div className="card" style={{ marginTop: '32px' }}>
          <form onSubmit={handleSubmit}>
            {error && (
              <div style={{ padding: '12px 16px', backgroundColor: 'rgba(220, 38, 38, 0.08)', borderLeft: '3px solid var(--error)', marginBottom: '24px', color: 'var(--error)', fontSize: '14px', display: 'flex', alignItems: 'center', gap: '8px' }}>
                <AlertTriangle size={18} />
                {error}
              </div>
            )}

            <div style={{ marginBottom: '24px' }}>
              <label className="label-uppercase" style={{ display: 'block', marginBottom: '8px' }}>
                Session Label
              </label>
              <input 
                type="text"
                className="text-input"
                value={label}
                onChange={(e) => setLabel(e.target.value)}
                placeholder="e.g. Cross-Bank Fraud Risk Demo"
                required
              />
              <span className="caption" style={{ marginTop: '4px', display: 'block' }}>
                Descriptive identifier displayed to all participating banks
              </span>
            </div>

            <div style={{ display: 'grid', gridTemplateColumns: 'repeat(auto-fit, minmax(220px, 1fr))', gap: '20px', marginBottom: '24px' }}>
              <div>
                <label className="label-uppercase" style={{ display: 'block', marginBottom: '8px' }}>
                  Participant Count (N Parties)
                </label>
                <select 
                  className="select-input"
                  value={participantCount}
                  onChange={(e) => setParticipantCount(e.target.value)}
                >
                  <option value={2}>2 Banks (Bank A + Bank B)</option>
                  <option value={3}>3 Banks (Bank A + Bank B + Bank C - Recommended)</option>
                  <option value={4}>4 Banks (Extended Multi-Party)</option>
                </select>
                <span className="caption" style={{ marginTop: '4px', display: 'block' }}>
                  Number of independent additive shares generated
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
                  <option value="private_inner_product">Private Inner Product &lt;x, w&gt;</option>
                  <option value="secure_addition">Secure Addition (x + y)</option>
                </select>
                <span className="caption" style={{ marginTop: '4px', display: 'block' }}>
                  Cryptographic routine executed by LASC C++ core
                </span>
              </div>

              <div>
                <label className="label-uppercase" style={{ display: 'block', marginBottom: '8px' }}>
                  Finite Field Modulus
                </label>
                <input 
                  type="number"
                  className="text-input"
                  value={fieldModulus}
                  disabled
                />
                <span className="caption" style={{ marginTop: '4px', display: 'block' }}>
                  GF(97) prime field used for standard demo
                </span>
              </div>
            </div>

            <div style={{ backgroundColor: 'var(--surface-soft)', padding: '20px', border: '1px solid var(--hairline)', marginBottom: '32px' }}>
              <h4 className="title-sm" style={{ marginBottom: '8px' }}>SESSION OWNER ROLE</h4>
              <p className="body-sm" style={{ color: 'var(--body)' }}>
                Creating this session will automatically assign your current browser tab as <strong>Bank A (Session Coordinator)</strong> and generate an unpredictable 6-character join code that other participants can enter from separate tabs or devices.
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
                {loading ? 'Creating Session...' : 'Create Session & Open Bank A Workspace'}
                <ArrowRight size={16} />
              </button>
            </div>
          </form>
        </div>
      </div>
    </div>
  );
}
