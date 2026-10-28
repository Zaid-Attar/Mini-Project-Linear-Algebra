import React from 'react';
import { Copy, Check, Users, ShieldAlert, Cpu } from 'lucide-react';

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
    waiting_for_participants: <span className="badge badge-warning">Waiting For Participants</span>,
    collecting_inputs: <span className="badge badge-primary">Collecting Inputs</span>,
    ready_to_compute: <span className="badge badge-success">Ready To Compute</span>,
    computing: <span className="badge badge-primary">Computing MPC...</span>,
    completed: <span className="badge badge-success">Computation Completed</span>,
    closed: <span className="badge badge-error">Session Closed</span>,
  };

  const participantsJoined = session.participants ? session.participants.length : 0;

  return (
    <div className="card-soft" style={{ marginBottom: '24px' }}>
      <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'flex-start', flexWrap: 'wrap', gap: '16px' }}>
        <div>
          <div style={{ display: 'flex', alignItems: 'center', gap: '12px', marginBottom: '8px' }}>
            <h2 className="title-md">{session.label || 'Cross-Bank Fraud Risk Session'}</h2>
            {statusBadges[session.status] || <span className="badge badge-neutral">{session.status}</span>}
          </div>
          <p className="body-sm" style={{ color: 'var(--muted)' }}>
            Session ID: <code style={{ color: 'var(--ink)' }}>{session.session_id}</code> • Prime Field: <strong style={{ color: 'var(--ink)' }}>GF({session.field_modulus})</strong> • Computation: <strong>{session.computation}</strong>
          </p>
        </div>

        <div style={{ display: 'flex', alignItems: 'center', gap: '12px', flexWrap: 'wrap' }}>
          <div style={{ background: 'var(--canvas)', border: '1px solid var(--hairline-strong)', padding: '8px 16px', display: 'flex', alignItems: 'center', gap: '8px' }}>
            <span className="label-uppercase" style={{ fontSize: '11px', color: 'var(--muted)' }}>Join Code:</span>
            <strong style={{ fontSize: '16px', letterSpacing: '2px', color: 'var(--primary)' }}>{session.join_code}</strong>
          </div>
          
          <button 
            onClick={copyLink} 
            className="btn btn-secondary"
            style={{ height: '42px', padding: '8px 18px', fontSize: '13px' }}
          >
            {copied ? <Check size={16} color="var(--success)" /> : <Copy size={16} />}
            {copied ? 'Copied URL' : 'Copy Join Link'}
          </button>
        </div>
      </div>

      <div style={{ marginTop: '20px', paddingTop: '16px', borderTop: '1px solid var(--hairline)', display: 'flex', gap: '32px', flexWrap: 'wrap' }}>
        <div>
          <span className="caption">PARTICIPANTS</span>
          <div style={{ fontSize: '15px', fontWeight: 700, color: 'var(--ink)', marginTop: '2px' }}>
            {participantsJoined} / {session.participant_count} Connected
          </div>
        </div>

        <div>
          <span className="caption">CURRENT IDENTITY</span>
          <div style={{ fontSize: '15px', fontWeight: 700, color: 'var(--primary)', marginTop: '2px' }}>
            Bank {currentParticipantId || 'A'}
          </div>
        </div>

        <div>
          <span className="caption">SMPC ENGINE</span>
          <div style={{ fontSize: '15px', fontWeight: 700, color: 'var(--ink)', marginTop: '2px' }}>
            Additive Sharing + Beaver Triples
          </div>
        </div>
      </div>
    </div>
  );
}
