import React from 'react';
import { Check, Clock, Play, Lock, ShieldCheck } from 'lucide-react';

export default function ComputationTimeline({ status }) {
  const steps = [
    { id: 'created', label: '1. Session Initialized' },
    { id: 'collecting_inputs', label: '2. Bank Ingestion & Inputs' },
    { id: 'ready_to_compute', label: '3. Multi-Party Readiness' },
    { id: 'computing', label: '4. Zero-Knowledge Computation' },
    { id: 'completed', label: '5. Result Reconstructed' },
  ];

  const getStepState = (stepId, index) => {
    const order = ['created', 'waiting_for_participants', 'collecting_inputs', 'ready_to_compute', 'computing', 'completed'];
    const currentIndex = order.indexOf(status);
    const stepTargetIndex = order.indexOf(stepId);

    if (currentIndex > stepTargetIndex) return 'done';
    if (currentIndex === stepTargetIndex || (stepId === 'collecting_inputs' && status === 'waiting_for_participants')) return 'active';
    return 'pending';
  };

  return (
    <div className="card-soft" style={{ marginBottom: '24px', padding: '20px 24px' }}>
      <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'center', marginBottom: '16px' }}>
        <span className="label-uppercase" style={{ fontSize: '11px', color: 'var(--muted)' }}>
          COLLABORATIVE LIFECYCLE PROGRESSION
        </span>
        <span className="caption" style={{ color: 'var(--primary)', display: 'flex', alignItems: 'center', gap: '4px' }}>
          <ShieldCheck size={14} /> Multi-Party State Machine Synchronized
        </span>
      </div>

      <div style={{ display: 'grid', gridTemplateColumns: `repeat(${steps.length}, 1fr)`, gap: '8px' }}>
        {steps.map((s, idx) => {
          const state = getStepState(s.id, idx);
          return (
            <div key={s.id} style={{ display: 'flex', flexDirection: 'column', gap: '8px' }}>
              <div style={{
                height: '5px',
                borderRadius: '999px',
                backgroundColor: state === 'done' ? 'var(--signal-orange-light)' : state === 'active' ? 'var(--ink)' : 'var(--dust-taupe)',
                transition: 'background-color 0.2s ease'
              }} />
              <div style={{
                fontSize: '12px',
                fontWeight: state === 'active' || state === 'done' ? 700 : 450,
                color: state === 'done' ? 'var(--clay-brown)' : state === 'active' ? 'var(--ink)' : 'var(--muted)',
                letterSpacing: '0.01em'
              }}>
                {s.label}
              </div>
            </div>
          );
        })}
      </div>
    </div>
  );
}
