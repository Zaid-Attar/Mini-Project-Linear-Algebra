import React, { useState } from 'react';
import { Send, CheckCircle2, RotateCcw, AlertTriangle, Lock } from 'lucide-react';

export default function TransactionForm({ participantId, onSubmitTransaction, onSubmitVector, isSubmitted, existingFeatures }) {
  const isBankA = participantId === 'A';

  const [mode, setMode] = useState(isBankA ? 'transaction' : 'vector');

  // Transaction fields
  const [amount, setAmount] = useState('24000');
  const [usualAmount, setUsualAmount] = useState('2000');
  const [freq, setFreq] = useState('8');
  const [newRecipient, setNewRecipient] = useState(true);

  // Vector fields (for co-party weights or custom vector)
  const [w0, setW0] = useState('2');
  const [w1, setW1] = useState('3');
  const [w2, setW2] = useState('5');

  const [loading, setLoading] = useState(false);
  const [error, setError] = useState('');

  // Live client-side feature calculation preview
  const amtNum = parseFloat(amount) || 0;
  const usualNum = parseFloat(usualAmount) || 1;
  const freqNum = parseInt(freq, 10) || 0;

  const previewAnomaly = usualNum > 0 ? Math.min(Math.floor(amtNum / usualNum), 10) : 0;
  const previewFreq = Math.min(Math.max(freqNum, 0), 10);
  const previewRecip = newRecipient ? 1 : 0;

  const handleApplyPreset = (preset) => {
    if (preset === 'spec') {
      setAmount('24000');
      setUsualAmount('2000');
      setFreq('8');
      setNewRecipient(true);
    } else if (preset === 'normal') {
      setAmount('1500');
      setUsualAmount('1000');
      setFreq('2');
      setNewRecipient(false);
    } else if (preset === 'severe') {
      setAmount('60000');
      setUsualAmount('2000');
      setFreq('15');
      setNewRecipient(true);
    }
  };

  const handleSubmit = async (e) => {
    e.preventDefault();
    setError('');
    setLoading(true);
    try {
      if (mode === 'transaction') {
        if (usualNum <= 0) {
          throw new Error('Usual amount must be strictly greater than zero');
        }
        await onSubmitTransaction({
          transaction_id: `TX-${Date.now().toString().slice(-4)}`,
          amount: amtNum,
          usual_amount: usualNum,
          transactions_last_hour: freqNum,
          new_recipient: newRecipient,
        });
      } else {
        const v0 = parseInt(w0, 10);
        const v1 = parseInt(w1, 10);
        const v2 = parseInt(w2, 10);
        if (isNaN(v0) || isNaN(v1) || isNaN(v2)) {
          throw new Error('Vector components must be valid integers');
        }
        await onSubmitVector([v0, v1, v2]);
      }
    } catch (err) {
      setError(err.message);
    } finally {
      setLoading(false);
    }
  };

  return (
    <div className="card" style={{ marginBottom: '24px' }}>
      <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'center', marginBottom: '20px', flexWrap: 'wrap', gap: '12px' }}>
        <div>
          <h3 className="title-md">
            BANK {participantId}: LOCAL INPUT WORKSPACE
          </h3>
          <p className="body-sm" style={{ color: 'var(--muted)' }}>
            Inputs remain local to your bank and are transformed into additive secret shares before multi-party execution.
          </p>
        </div>

        {/* Input Type Selector */}
        <div style={{ display: 'flex', gap: '8px' }}>
          <button 
            type="button"
            className={`btn ${mode === 'transaction' ? 'btn-primary' : 'btn-secondary'}`}
            style={{ height: '36px', padding: '6px 16px', fontSize: '12px' }}
            onClick={() => setMode('transaction')}
          >
            Transaction Record
          </button>
          <button 
            type="button"
            className={`btn ${mode === 'vector' ? 'btn-primary' : 'btn-secondary'}`}
            style={{ height: '36px', padding: '6px 16px', fontSize: '12px' }}
            onClick={() => setMode('vector')}
          >
            Model Weights / Vector
          </button>
        </div>
      </div>

      {isSubmitted && existingFeatures ? (
        <div style={{ backgroundColor: 'var(--canvas)', border: '1px solid var(--hairline)', borderRadius: '24px', padding: '20px', marginBottom: '20px' }}>
          <div style={{ display: 'flex', alignItems: 'center', gap: '10px', color: 'var(--success)', marginBottom: '8px' }}>
            <CheckCircle2 size={20} />
            <strong style={{ fontSize: '15px' }}>Input Submitted &amp; Cryptographically Encoded</strong>
          </div>
          <p className="body-sm" style={{ color: 'var(--body)' }}>
            Normalized local feature vector: <code style={{ fontWeight: 700, fontSize: '15px', color: 'var(--ink)', padding: '4px 12px', borderRadius: '999px', background: 'var(--surface-white)', border: '1px solid var(--hairline)' }}>[{existingFeatures.join(', ')}]</code>
          </p>
          <p className="caption" style={{ marginTop: '8px', display: 'flex', alignItems: 'center', gap: '4px' }}>
            <Lock size={12} /> Additive secret shares generated locally. Zero plaintext disclosed to other participants.
          </p>
        </div>
      ) : null}

      <form onSubmit={handleSubmit}>
        {error && (
          <div style={{ padding: '14px 20px', backgroundColor: 'rgba(200, 30, 30, 0.08)', border: '1px solid rgba(200, 30, 30, 0.25)', borderRadius: '20px', marginBottom: '20px', color: 'var(--error)', fontSize: '14px', display: 'flex', alignItems: 'center', gap: '8px' }}>
            <AlertTriangle size={18} />
            {error}
          </div>
        )}

        {mode === 'transaction' ? (
          <div>
            {/* Presets */}
            <div style={{ marginBottom: '20px', display: 'flex', alignItems: 'center', gap: '8px', flexWrap: 'wrap' }}>
              <span className="caption">LOAD SAMPLE PRESET:</span>
              <button 
                type="button" 
                onClick={() => handleApplyPreset('spec')}
                className="btn btn-secondary" 
                style={{ height: '32px', padding: '4px 12px', fontSize: '11px' }}
              >
                Standard Transaction (24k / 2k / 8 / Yes)
              </button>
              <button 
                type="button" 
                onClick={() => handleApplyPreset('normal')}
                className="btn btn-secondary" 
                style={{ height: '32px', padding: '4px 12px', fontSize: '11px' }}
              >
                Low Risk (1.5k / 1k / 2 / No)
              </button>
              <button 
                type="button" 
                onClick={() => handleApplyPreset('severe')}
                className="btn btn-secondary" 
                style={{ height: '32px', padding: '4px 12px', fontSize: '11px' }}
              >
                Elevated Risk (60k / 2k / 15 / Yes)
              </button>
            </div>

            <div style={{ display: 'grid', gridTemplateColumns: 'repeat(auto-fit, minmax(240px, 1fr))', gap: '20px', marginBottom: '24px' }}>
              <div>
                <label className="label-uppercase" style={{ display: 'block', marginBottom: '8px' }}>
                  Transaction Amount (INR)
                </label>
                <input 
                  type="number"
                  className="text-input"
                  value={amount}
                  onChange={(e) => setAmount(e.target.value)}
                  min="0"
                  required
                />
                <span className="caption" style={{ marginTop: '4px', display: 'block' }}>Raw transaction value</span>
              </div>

              <div>
                <label className="label-uppercase" style={{ display: 'block', marginBottom: '8px' }}>
                  Customer Usual Amount (INR)
                </label>
                <input 
                  type="number"
                  className="text-input"
                  value={usualAmount}
                  onChange={(e) => setUsualAmount(e.target.value)}
                  min="1"
                  required
                />
                <span className="caption" style={{ marginTop: '4px', display: 'block' }}>Historical baseline for ratio</span>
              </div>

              <div>
                <label className="label-uppercase" style={{ display: 'block', marginBottom: '8px' }}>
                  Transactions In Last Hour
                </label>
                <input 
                  type="number"
                  className="text-input"
                  value={freq}
                  onChange={(e) => setFreq(e.target.value)}
                  min="0"
                  required
                />
                <span className="caption" style={{ marginTop: '4px', display: 'block' }}>Velocity/frequency indicator</span>
              </div>

              <div>
                <label className="label-uppercase" style={{ display: 'block', marginBottom: '8px' }}>
                  New Recipient
                </label>
                <div style={{ display: 'flex', gap: '8px', height: '48px' }}>
                  <button
                    type="button"
                    className={`btn ${newRecipient ? 'btn-primary' : 'btn-secondary'}`}
                    style={{ flex: 1, height: '48px', padding: 0 }}
                    onClick={() => setNewRecipient(true)}
                  >
                    Yes (1)
                  </button>
                  <button
                    type="button"
                    className={`btn ${!newRecipient ? 'btn-primary' : 'btn-secondary'}`}
                    style={{ flex: 1, height: '48px', padding: 0 }}
                    onClick={() => setNewRecipient(false)}
                  >
                    No (0)
                  </button>
                </div>
                <span className="caption" style={{ marginTop: '4px', display: 'block' }}>First-time destination account</span>
              </div>
            </div>

            {/* Feature Extraction Pipeline Breakdown */}
            <div style={{ backgroundColor: 'var(--canvas)', border: '1px solid var(--hairline)', borderRadius: '24px', padding: '20px', marginBottom: '24px' }}>
              <div className="label-uppercase" style={{ fontSize: '11px', color: 'var(--muted)', marginBottom: '8px' }}>
                LOCAL DETERMINISTIC FEATURE ENGINEERING:
              </div>
              <div style={{ display: 'grid', gridTemplateColumns: 'repeat(auto-fit, minmax(200px, 1fr))', gap: '16px' }}>
                <div>
                  <span className="caption">Amount Anomaly: min(floor(amt / usual), 10)</span>
                  <div style={{ fontWeight: 700, fontSize: '18px', color: 'var(--ink)' }}>
                    = {previewAnomaly}
                  </div>
                </div>
                <div>
                  <span className="caption">Velocity: min(tx_last_hour, 10)</span>
                  <div style={{ fontWeight: 700, fontSize: '18px', color: 'var(--ink)' }}>
                    = {previewFreq}
                  </div>
                </div>
                <div>
                  <span className="caption">New Recipient: 1 if true, 0 if false</span>
                  <div style={{ fontWeight: 700, fontSize: '18px', color: 'var(--ink)' }}>
                    = {previewRecip}
                  </div>
                </div>
                <div>
                  <span className="caption">Normalized Feature Vector (x)</span>
                  <div style={{ fontWeight: 700, fontSize: '18px', color: 'var(--primary)' }}>
                    [{previewAnomaly}, {previewFreq}, {previewRecip}]
                  </div>
                </div>
              </div>
            </div>
          </div>
        ) : (
          <div style={{ marginBottom: '24px' }}>
            <p className="body-sm" style={{ marginBottom: '16px', color: 'var(--muted)' }}>
              Enter 3-dimensional normalized model weights or coefficient vector:
            </p>
            <div style={{ display: 'grid', gridTemplateColumns: 'repeat(3, 1fr)', gap: '16px', maxWidth: '600px' }}>
              <div>
                <label className="label-uppercase" style={{ display: 'block', marginBottom: '8px' }}>Weight 0 (w₀)</label>
                <input 
                  type="number" 
                  className="text-input" 
                  value={w0} 
                  onChange={(e) => setW0(e.target.value)} 
                  required 
                />
              </div>
              <div>
                <label className="label-uppercase" style={{ display: 'block', marginBottom: '8px' }}>Weight 1 (w₁)</label>
                <input 
                  type="number" 
                  className="text-input" 
                  value={w1} 
                  onChange={(e) => setW1(e.target.value)} 
                  required 
                />
              </div>
              <div>
                <label className="label-uppercase" style={{ display: 'block', marginBottom: '8px' }}>Weight 2 (w₂)</label>
                <input 
                  type="number" 
                  className="text-input" 
                  value={w2} 
                  onChange={(e) => setW2(e.target.value)} 
                  required 
                />
              </div>
            </div>
            <span className="caption" style={{ marginTop: '8px', display: 'block' }}>
              Standard baseline weights: [2, 3, 5]
            </span>
          </div>
        )}

        <div style={{ display: 'flex', gap: '16px' }}>
          <button 
            type="submit" 
            className="btn btn-primary"
            disabled={loading}
          >
            <Send size={16} />
            {loading ? 'Submitting to Backend...' : (isSubmitted ? 'Update & Re-Submit' : 'Submit Private Input')}
          </button>
        </div>
      </form>
    </div>
  );
}
