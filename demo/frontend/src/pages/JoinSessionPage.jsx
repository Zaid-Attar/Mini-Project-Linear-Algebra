import React, { useState, useEffect } from 'react';
import { ArrowRight, AlertTriangle, Key, Users, Building2 } from 'lucide-react';
import MTricolorBar from '../components/MTricolorBar';

export default function JoinSessionPage({ onJoinSession, onNavigate, initialCode }) {
  const [joinCode, setJoinCode] = useState(initialCode || '');
  const [selectedRole, setSelectedRole] = useState('Bank B');
  const [customName, setCustomName] = useState('');
  const [loading, setLoading] = useState(false);
  const [error, setError] = useState('');

  useEffect(() => {
    if (initialCode) {
      setJoinCode(initialCode);
    }
  }, [initialCode]);

  const bankOptions = [
    { value: 'Bank B', label: 'Bank B (Model Weights / Co-Party Node)' },
    { value: 'Bank C', label: 'Bank C (Multi-Party Compute Participant)' },
    { value: 'Bank D', label: 'Bank D (Syndicate Verification Node)' },
    { value: 'Bank E', label: 'Bank E (Regional Banking Participant)' },
    { value: 'Bank F', label: 'Bank F (Institutional Risk Participant)' },
    { value: 'Bank G', label: 'Bank G (Cross-Border Partner Node)' },
    { value: 'Bank H', label: 'Bank H (Collaborative Audit Node)' },
    { value: 'Bank I', label: 'Bank I (Extended Banking Participant)' },
    { value: 'Bank J', label: 'Bank J (Consortium Participant)' },
    { value: 'custom', label: 'Custom Financial Institution Name...' },
  ];

  const handleSubmit = async (e) => {
    e.preventDefault();
    setError('');
    setLoading(true);
    try {
      if (!joinCode.trim()) {
        throw new Error('Please enter a valid session join code');
      }
      const label = selectedRole === 'custom' 
        ? (customName.trim() || 'Participating Bank') 
        : selectedRole;
      await onJoinSession(joinCode.trim().toUpperCase(), label);
    } catch (err) {
      setError(err.message);
    } finally {
      setLoading(false);
    }
  };

  return (
    <div className="section-padding">
      <div className="container" style={{ maxWidth: '640px' }}>
        <div style={{ marginBottom: '32px' }}>
          <span className="label-uppercase" style={{ color: 'var(--primary)' }}>PARTICIPANT AUTHENTICATION</span>
          <h1 className="display-md" style={{ marginTop: '8px', marginBottom: '12px' }}>
            Join Active Bank Collaboration Session
          </h1>
          <p className="body-md" style={{ color: 'var(--muted)' }}>
            Enter the 6-character session join code provided by the session coordinator to connect your banking node to the secure computation quorum.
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
                Session Join Code
              </label>
              <div style={{ position: 'relative' }}>
                <input 
                  type="text"
                  className="text-input"
                  value={joinCode}
                  onChange={(e) => setJoinCode(e.target.value.toUpperCase())}
                  placeholder="e.g. 7X9K2P"
                  maxLength={12}
                  style={{ fontSize: '20px', fontWeight: 700, letterSpacing: '3px', textTransform: 'uppercase', fontFamily: 'monospace' }}
                  required
                />
                <Key size={18} style={{ position: 'absolute', right: '16px', top: '15px', color: 'var(--muted)' }} />
              </div>
              <span className="caption" style={{ marginTop: '4px', display: 'block' }}>
                6-character alphanumeric code generated at session creation
              </span>
            </div>

            <div style={{ marginBottom: '24px' }}>
              <label className="label-uppercase" style={{ display: 'block', marginBottom: '8px' }}>
                Participant Identity / Bank Node
              </label>
              <select 
                className="select-input"
                value={selectedRole}
                onChange={(e) => setSelectedRole(e.target.value)}
              >
                {bankOptions.map(opt => (
                  <option key={opt.value} value={opt.value}>
                    {opt.label}
                  </option>
                ))}
              </select>
              <span className="caption" style={{ marginTop: '4px', display: 'block' }}>
                Identifies your banking node during multi-party secret sharing
              </span>
            </div>

            {selectedRole === 'custom' && (
              <div style={{ marginBottom: '24px' }}>
                <label className="label-uppercase" style={{ display: 'block', marginBottom: '8px' }}>
                  Custom Institution Name
                </label>
                <input 
                  type="text"
                  className="text-input"
                  value={customName}
                  onChange={(e) => setCustomName(e.target.value)}
                  placeholder="e.g. Apex Global Bank"
                  required
                />
              </div>
            )}

            <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'center', flexWrap: 'wrap', gap: '16px' }}>
              <button 
                type="button" 
                onClick={() => onNavigate('home')} 
                className="btn btn-secondary"
              >
                Back to Overview
              </button>

              <button 
                type="submit" 
                className="btn btn-primary"
                disabled={loading}
              >
                {loading ? 'Connecting Node...' : 'Authenticate & Join Quorum'}
                <ArrowRight size={16} />
              </button>
            </div>
          </form>
        </div>
      </div>
    </div>
  );
}
