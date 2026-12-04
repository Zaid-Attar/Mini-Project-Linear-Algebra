import React from 'react';
import { ShieldCheck, ShieldAlert, CheckCircle, Clock, Lock, Users } from 'lucide-react';

export default function ParticipantList({ participants, requiredCount, currentParticipantId, sessionStatus }) {
  const count = Math.max(2, Math.min(requiredCount || 3, 10));
  const participantSlots = [];

  for (let i = 0; i < count; ++i) {
    const id = String.fromCharCode(65 + i); // 'A', 'B', 'C', ..., 'J'
    const joined = participants ? participants.find(p => p.participant_id === id) : null;
    
    // Determine accurate status based on actual backend data
    let statusLabel = 'Waiting for participant';
    let statusVariant = 'neutral'; // 'neutral', 'warning', 'primary', 'success'

    if (joined) {
      if (sessionStatus === 'completed') {
        statusLabel = 'Computation completed';
        statusVariant = 'success';
      } else if (joined.has_input) {
        if (sessionStatus === 'ready_to_compute') {
          statusLabel = 'Ready for computation';
          statusVariant = 'success';
        } else {
          statusLabel = 'Dataset uploaded & validated';
          statusVariant = 'primary';
        }
      } else {
        statusLabel = 'Joined (Awaiting data)';
        statusVariant = 'warning';
      }
    }

    participantSlots.push({
      id,
      label: joined ? joined.label : `Bank ${id}`,
      joined: !!joined,
      hasInput: joined ? joined.has_input : false,
      isCurrent: id === currentParticipantId,
      statusLabel,
      statusVariant,
    });
  }

  const joinedCount = participantSlots.filter(s => s.joined).length;
  const readyCount = participantSlots.filter(s => s.hasInput).length;

  return (
    <div className="card" style={{ marginBottom: '24px' }}>
      <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'center', marginBottom: '16px', flexWrap: 'wrap', gap: '8px' }}>
        <div>
          <h3 className="title-sm">MULTI-BANK PARTICIPANT MATRIX ({joinedCount}/{count} Joined)</h3>
          <p className="caption" style={{ color: 'var(--muted)', marginTop: '2px' }}>
            {readyCount} of {count} banking nodes have submitted validated secret inputs
          </p>
        </div>
        <span className="caption" style={{ display: 'flex', alignItems: 'center', gap: '6px', color: 'var(--muted)' }}>
          <Lock size={12} color="var(--signal-orange)" />
          Zero-Knowledge Isolation Active
        </span>
      </div>

      <div style={{ display: 'grid', gridTemplateColumns: 'repeat(auto-fit, minmax(260px, 1fr))', gap: '14px' }}>
        {participantSlots.map(slot => (
          <div 
            key={slot.id}
            style={{
              padding: '18px',
              borderRadius: '24px',
              border: slot.isCurrent ? '1.5px solid var(--ink)' : '1px solid var(--hairline)',
              backgroundColor: slot.isCurrent ? 'var(--surface-white)' : 'var(--canvas)',
              display: 'flex',
              flexDirection: 'column',
              gap: '8px'
            }}
          >
            <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'center' }}>
              <div style={{ display: 'flex', alignItems: 'center', gap: '10px' }}>
                <span style={{ 
                  width: '32px', 
                  height: '32px', 
                  borderRadius: '50%',
                  background: slot.joined ? 'var(--ink)' : 'var(--dust-taupe)', 
                  color: 'var(--canvas)',
                  display: 'flex',
                  alignItems: 'center',
                  justifyContent: 'center',
                  fontWeight: 700,
                  fontSize: '13px'
                }}>
                  {slot.id}
                </span>
                <span style={{ fontWeight: 700, color: 'var(--ink)' }}>{slot.label}</span>
                {slot.isCurrent && (
                  <span className="badge badge-primary" style={{ fontSize: '10px', padding: '2px 6px' }}>Your Node</span>
                )}
              </div>

              <span className={`badge badge-${slot.statusVariant}`} style={{ fontSize: '10px' }}>
                {slot.joined ? (slot.hasInput ? 'Input Registered' : 'Connected') : 'Awaiting'}
              </span>
            </div>

            <div style={{ marginTop: '8px', paddingTop: '8px', borderTop: '1px solid var(--hairline)', display: 'flex', justifyContent: 'space-between', alignItems: 'center' }}>
              <span className="caption">Node Status:</span>
              <span style={{ 
                fontSize: '12px', 
                fontWeight: slot.joined ? 700 : 400,
                color: slot.statusVariant === 'success' ? 'var(--success)' : slot.statusVariant === 'primary' ? 'var(--primary)' : slot.statusVariant === 'warning' ? 'var(--warning)' : 'var(--muted)'
              }}>
                {slot.statusLabel}
              </span>
            </div>

            <div className="caption" style={{ fontSize: '11px', color: 'var(--muted-soft)' }}>
              {slot.hasInput 
                ? (slot.isCurrent ? 'Local inputs transformed into additive secret shares' : 'Encrypted cryptographic shares stored; raw data hidden')
                : (slot.joined ? 'Connected to session; awaiting private dataset ingestion' : 'Bank participant has not joined yet')}
            </div>
          </div>
        ))}
      </div>
    </div>
  );
}
