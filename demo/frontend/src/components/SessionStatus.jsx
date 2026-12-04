import React from 'react';
import { Copy, Check, Users, ShieldAlert, Cpu, Lock } from 'lucide-react';

export default function SessionStatus({ session, currentParticipantId }) {
  const [copied, setCopied] = React.useState(false);

  if (!session) return null;

  const joinUrl = `${window.location.origin}?join=${session.join_code}`;

  const copyLink = () => {
    navigator.clipboard.writeText(joinUrl);
    setCopied(true);
    setTimeout(() => setCopied(false), 2000);
  };

  const statusBadges = {
    waiting_for_participants: <span className="badge badge-warning">Awaiting Bank Participants</span>,
    collecting_inputs: <span className="badge badge-primary">Collecting Bank Inputs</span>,
    ready_to_compute: <span className="badge badge-success">Ready For Computation</span>,
    computing: <span className="badge badge-primary">Executing SMPC...</span>,
    completed: <span className="badge badge-success">Computation Completed</span>,
    closed: <span className="badge badge-error">Session Closed</span>,
  };

  const participantsJoined = session.participants ? session.participants.length : 0;
  const computationLabel = session.computation === 'private_inner_product' 
    ? 'Private Collaborative Inner Product' 
    : session.computation;

  return (
    <div className="card-soft" style={{ marginBottom: '24px' }}>
      <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'flex-start', flexWrap: 'wrap', gap: '16px' }}>
        <div>
          <div style={{ display: 'flex', alignItems: 'center', gap: '12px', marginBottom: '8px' }}>
            <h2 className="title-md">{session.label || 'Cross-Bank Fraud Risk Collaboration'}</h2>
            {statusBadges[session.status] || <span className="badge badge-neutral">{session.status}</span>}
          </div>
          <p className="body-sm" style={{ color: 'var(--muted)' }}>
            Session ID: <code style={{ color: 'var(--ink)' }}>{session.session_id}</code> • Protocol: <strong>{computationLabel}</strong> • Security: <strong style={{ color: 'var(--primary)' }}>Zero-Knowledge SMPC</strong>
          </p>
        </div>

        <div style={{ display: 'flex', alignItems: 'center', gap: '12px', flexWrap: 'wrap' }}>
          <div style={{ background: 'var(--canvas)', border: '1px solid var(--hairline-strong)', borderRadius: '999px', padding: '8px 20px', display: 'flex', alignItems: 'center', gap: '8px' }}>
            <span className="label-uppercase" style={{ fontSize: '11px', color: 'var(--muted)' }}>Session Join Code:</span>
            <strong style={{ fontSize: '18px', letterSpacing: '2px', color: 'var(--ink)', fontFamily: 'monospace' }}>{session.join_code}</strong>
          </div>
          
          <button 
            onClick={copyLink} 
            className="btn btn-secondary"
            style={{ height: '42px', padding: '8px 18px', fontSize: '13px' }}
          >
            {copied ? <Check size={16} color="var(--success)" /> : <Copy size={16} />}
            {copied ? 'Copied Join URL' : 'Copy Invitation Link'}
          </button>
        </div>
      </div>

      <div style={{ marginTop: '20px', paddingTop: '16px', borderTop: '1px solid var(--hairline)', display: 'flex', gap: '32px', flexWrap: 'wrap' }}>
        <div>
          <span className="caption">PARTICIPATING QUORUM</span>
          <div style={{ fontWeight: 700, fontSize: '15px', color: 'var(--ink)' }}>
            {participantsJoined} / {session.participant_count} Financial Institutions
          </div>
        </div>

        <div>
          <span className="caption">YOUR IDENTITY</span>
          <div style={{ fontWeight: 700, fontSize: '15px', color: 'var(--primary)' }}>
            Bank {currentParticipantId} (Connected Node)
          </div>
        </div>

        <div>
          <span className="caption">PRIVACY ISOLATION</span>
          <div style={{ fontWeight: 700, fontSize: '15px', color: 'var(--success)', display: 'flex', alignItems: 'center', gap: '4px' }}>
            <Lock size={14} /> Homomorphic Secret Sharing Active
          </div>
        </div>
      </div>
    </div>
  );
}
