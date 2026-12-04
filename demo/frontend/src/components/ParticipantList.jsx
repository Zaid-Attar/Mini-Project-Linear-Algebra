import React from 'react';
import { ShieldCheck, ShieldAlert, CheckCircle, Clock, Lock } from 'lucide-react';

export default function ParticipantList({ participants, requiredCount, currentParticipantId }) {
  const participantSlots = [];
  const alphabet = ['A', 'B', 'C', 'D', 'E'];

  for (let i = 0; i < requiredCount; ++i) {
    const id = alphabet[i];
    const joined = participants ? participants.find(p => p.participant_id === id) : null;
    participantSlots.push({
      id,
      label: joined ? joined.label : `Bank ${id}`,
      joined: !!joined,
      hasInput: joined ? joined.has_input : false,
      isCurrent: id === currentParticipantId,
    });
  }

  return (
    <div className="card" style={{ marginBottom: '24px' }}>
      <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'center', marginBottom: '16px' }}>
        <h3 className="title-sm">MULTI-BANK PARTICIPANT MATRIX</h3>
        <span className="caption">
          <Lock size={12} style={{ display: 'inline', verticalAlign: 'middle', marginRight: '4px' }} />
          Zero-Knowledge Privacy Boundary Active
        </span>
      </div>

      <div style={{ display: 'grid', gridTemplateColumns: 'repeat(auto-fit, minmax(280px, 1fr))', gap: '16px' }}>
        {participantSlots.map(slot => (
          <div 
            key={slot.id}
            style={{
              padding: '16px',
              border: slot.isCurrent ? '2px solid var(--primary)' : '1px solid var(--hairline)',
              backgroundColor: slot.isCurrent ? 'rgba(28, 105, 212, 0.02)' : 'var(--surface-card)',
              display: 'flex',
              flexDirection: 'column',
              gap: '8px'
            }}
          >
            <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'center' }}>
              <div style={{ display: 'flex', alignItems: 'center', gap: '8px' }}>
                <span style={{ 
                  width: '28px', 
                  height: '28px', 
                  background: slot.joined ? 'var(--ink)' : 'var(--hairline-strong)', 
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
                  <span className="badge badge-primary" style={{ fontSize: '10px', padding: '2px 6px' }}>You</span>
                )}
              </div>

              {slot.joined ? (
                <span className="badge badge-success" style={{ fontSize: '10px' }}>Connected</span>
              ) : (
                <span className="badge badge-neutral" style={{ fontSize: '10px' }}>Waiting...</span>
              )}
            </div>

            <div style={{ marginTop: '8px', paddingTop: '8px', borderTop: '1px solid var(--hairline)', display: 'flex', justifyContent: 'space-between', alignItems: 'center' }}>
              <span className="caption">Input Submission:</span>
              {slot.hasInput ? (
                <span style={{ display: 'flex', alignItems: 'center', gap: '4px', color: 'var(--success)', fontSize: '12px', fontWeight: 700 }}>
                  <CheckCircle size={14} /> Registered
                </span>
              ) : slot.joined ? (
                <span style={{ display: 'flex', alignItems: 'center', gap: '4px', color: 'var(--warning)', fontSize: '12px', fontWeight: 400 }}>
                  <Clock size={14} /> Awaiting Input
                </span>
              ) : (
                <span style={{ color: 'var(--muted)', fontSize: '12px' }}>Not joined</span>
              )}
            </div>

            <div className="caption" style={{ fontSize: '11px', color: 'var(--muted-soft)' }}>
              {slot.hasInput 
                ? (slot.isCurrent ? 'Local input stored in your workspace' : 'Private input held by peer; concealed from your view')
                : 'Participant must submit vector or transaction'}
            </div>
          </div>
        ))}
      </div>
    </div>
  );
}
