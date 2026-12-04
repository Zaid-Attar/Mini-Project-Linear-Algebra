import React, { useState, useEffect, useCallback } from 'react';
import { 
  ShieldCheck, 
  Users, 
  ArrowRight, 
  CheckCircle, 
  Clock, 
  Play, 
  Database, 
  RefreshCw, 
  Lock, 
  Building2,
  FileCheck2,
  Cpu
} from 'lucide-react';
import MTricolorBar from '../components/MTricolorBar';
import { api } from '../api/client';

export default function HomePage({ onNavigate, session, onSelectSession }) {
  const [metrics, setMetrics] = useState({
    total_active_sessions: 0,
    total_participating_banks: 0,
    sessions_awaiting_participants: 0,
    sessions_ready_to_compute: 0,
    completed_computations: 0,
    verifications_passed: 0
  });
  const [sessionsList, setSessionsList] = useState([]);
  const [loading, setLoading] = useState(true);
  const [wakingBackend, setWakingBackend] = useState(false);
  const [backendError, setBackendError] = useState('');
  const [lastRefreshed, setLastRefreshed] = useState(null);

  const fetchDashboardData = useCallback(async () => {
    setLoading(true);
    setBackendError('');
    const wakeTimer = setTimeout(() => {
      setWakingBackend(true);
    }, 2500);

    try {
      const data = await api.listSessions();
      if (data && data.summary) {
        setMetrics(data.summary);
      }
      if (data && data.sessions) {
        setSessionsList(data.sessions);
      }
      setLastRefreshed(new Date());
    } catch (err) {
      setBackendError(err && err.message ? err.message : 'Unable to reach computation backend.');
    } finally {
      clearTimeout(wakeTimer);
      setWakingBackend(false);
      setLoading(false);
    }
  }, []);

  useEffect(() => {
    fetchDashboardData();
  }, [fetchDashboardData]);

  const getStatusBadge = (status) => {
    switch (status) {
      case 'ready_to_compute':
        return <span className="badge badge-success">Ready For Computation</span>;
      case 'completed':
        return <span className="badge badge-success">Computation Completed</span>;
      case 'collecting_inputs':
        return <span className="badge badge-primary">Collecting Inputs</span>;
      case 'waiting_for_participants':
        return <span className="badge badge-warning">Awaiting Bank Nodes</span>;
      case 'closed':
        return <span className="badge badge-error">Closed</span>;
      default:
        return <span className="badge badge-neutral">{status}</span>;
    }
  };

  return (
    <div>
      {/* Dark Stadium Hero Frame */}
      <div style={{ padding: '0 24px' }}>
        <section className="hero-band-dark">
          {/* Decorative Light Signal Orange Orbital Arcs */}
          <svg
            aria-hidden="true"
            viewBox="0 0 1200 420"
            style={{
              position: 'absolute',
              inset: 0,
              width: '100%',
              height: '100%',
              pointerEvents: 'none',
              opacity: 0.45,
            }}
          >
            <path
              d="M -80 340 Q 420 40 1280 240"
              fill="none"
              stroke="#F37338"
              strokeWidth="1.2"
            />
            <circle
              cx="1040"
              cy="190"
              r="140"
              fill="none"
              stroke="#F37338"
              strokeWidth="1"
              strokeOpacity="0.45"
            />
          </svg>

          <div style={{ position: 'relative', zIndex: 1, maxWidth: '880px' }}>
            <div style={{ display: 'flex', alignItems: 'center', gap: '12px', marginBottom: '20px', flexWrap: 'wrap' }}>
              <span
                className="badge"
                style={{
                  backgroundColor: 'rgba(243, 240, 238, 0.12)',
                  color: '#F3F0EE',
                  border: '1px solid rgba(243, 240, 238, 0.24)',
                }}
              >
                <span style={{ width: '6px', height: '6px', borderRadius: '50%', backgroundColor: '#F37338' }} />
                Financial Privacy Infrastructure
              </span>
              <span className="caption" style={{ color: 'var(--on-dark-soft)' }}>
                Powered by C++17 Secure Multi-Party Computation
              </span>
            </div>

            <h1 className="display-xl" style={{ marginBottom: '24px' }}>
              Cross-Bank Collaborative Fraud Risk Intelligence
            </h1>

            <p className="body-md" style={{ color: 'var(--on-dark-soft)', fontSize: '18px', marginBottom: '40px', maxWidth: '780px', lineHeight: 1.5 }}>
              Enable financial institutions to jointly compute collaborative fraud-risk scores and detect multi-bank syndicates using additive secret sharing and Beaver multiplication triples — with strict mathematical guarantees that raw customer records and proprietary transaction data never leave local bank perimeters.
            </p>

            <div style={{ display: 'flex', gap: '14px', flexWrap: 'wrap', alignItems: 'center' }}>
              {session ? (
                <button 
                  onClick={() => onNavigate('workspace')} 
                  className="btn btn-primary"
                  style={{ height: '48px', padding: '0 26px', fontSize: '15px' }}
                >
                  Return to Active Session ({session.session_id.slice(0, 12)}...)
                  <ArrowRight size={16} />
                </button>
              ) : (
                <button 
                  onClick={() => onNavigate('create')} 
                  className="btn btn-primary"
                  style={{ height: '48px', padding: '0 26px', fontSize: '15px' }}
                >
                  <Building2 size={18} />
                  Initialize New Bank Session
                  <ArrowRight size={16} />
                </button>
              )}

              <button 
                onClick={() => onNavigate('join')} 
                className="btn btn-secondary-on-dark"
                style={{ height: '48px', padding: '0 26px', fontSize: '15px' }}
              >
                Join Session With Code
              </button>

              <button 
                onClick={() => onNavigate('batch')} 
                className="btn btn-secondary-on-dark"
                style={{ height: '48px', padding: '0 26px', fontSize: '15px' }}
              >
                <Database size={16} />
                Batch Dataset Ingestion
              </button>
            </div>
          </div>
        </section>
      </div>

      <MTricolorBar />

      {/* Business-Level Metric KPI Cards */}
      <section className="section-padding" style={{ paddingBottom: '32px' }}>
        <div className="container">
          <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'flex-end', marginBottom: '24px', flexWrap: 'wrap', gap: '16px' }}>
            <div>
              <span className="label-uppercase" style={{ color: 'var(--primary)' }}>NETWORK OVERVIEW</span>
              <h2 className="display-sm" style={{ marginTop: '6px' }}>
                Multi-Bank Collaboration Telemetry
              </h2>
            </div>
            <div style={{ display: 'flex', alignItems: 'center', gap: '12px' }}>
              {lastRefreshed && (
                <span className="caption" style={{ color: 'var(--muted)' }}>
                  Updated {lastRefreshed.toLocaleTimeString()}
                </span>
              )}
              <button 
                onClick={fetchDashboardData} 
                className="btn btn-secondary"
                style={{ height: '36px', padding: '0 14px', fontSize: '12px' }}
              >
                <RefreshCw size={14} className={loading ? 'spin' : ''} />
                Refresh
              </button>
            </div>
          </div>

          {wakingBackend && loading && (
            <div style={{ padding: '14px 20px', backgroundColor: 'rgba(243, 115, 56, 0.1)', border: '1px solid rgba(243, 115, 56, 0.35)', borderRadius: '20px', marginBottom: '20px', color: 'var(--ink)', fontSize: '14px', display: 'flex', alignItems: 'center', gap: '10px' }}>
              <Clock size={18} color="var(--signal-orange)" />
              <span>Waking C++ computation backend... Free-tier instances can take up to 60 seconds after inactivity.</span>
            </div>
          )}

          {backendError && (
            <div style={{ padding: '14px 20px', backgroundColor: 'rgba(200, 30, 30, 0.08)', border: '1px solid rgba(200, 30, 30, 0.25)', borderRadius: '20px', marginBottom: '20px', color: 'var(--error)', fontSize: '14px', display: 'flex', alignItems: 'center', justifyContent: 'space-between', flexWrap: 'wrap', gap: '12px' }}>
              <span>{backendError}</span>
              <button
                onClick={fetchDashboardData}
                className="btn btn-secondary"
                style={{ height: '34px', padding: '0 14px', fontSize: '12px' }}
              >
                Retry Connection
              </button>
            </div>
          )}

          <div style={{ display: 'grid', gridTemplateColumns: 'repeat(auto-fit, minmax(220px, 1fr))', gap: '20px' }}>
            {/* KPI 1 */}
            <div className="card" style={{ padding: '28px' }}>
              <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'flex-start' }}>
                <span className="caption">ACTIVE COLLABORATIONS</span>
                <div style={{ width: '36px', height: '36px', borderRadius: '50%', backgroundColor: 'var(--surface-soft)', display: 'flex', alignItems: 'center', justifyContent: 'center' }}>
                  <Building2 size={18} color="var(--ink)" />
                </div>
              </div>
              <div style={{ fontSize: '38px', fontWeight: 500, letterSpacing: '-0.02em', color: 'var(--ink)', margin: '12px 0 4px 0' }}>
                {metrics.total_active_sessions}
              </div>
              <p className="caption" style={{ color: 'var(--muted)' }}>
                Active multi-bank collaboration sessions
              </p>
            </div>

            {/* KPI 2 */}
            <div className="card" style={{ padding: '28px' }}>
              <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'flex-start' }}>
                <span className="caption">PARTICIPATING BANK NODES</span>
                <div style={{ width: '36px', height: '36px', borderRadius: '50%', backgroundColor: 'var(--surface-soft)', display: 'flex', alignItems: 'center', justifyContent: 'center' }}>
                  <Users size={18} color="var(--ink)" />
                </div>
              </div>
              <div style={{ fontSize: '38px', fontWeight: 500, letterSpacing: '-0.02em', color: 'var(--ink)', margin: '12px 0 4px 0' }}>
                {metrics.total_participating_banks}
              </div>
              <p className="caption" style={{ color: 'var(--muted)' }}>
                Connected financial participant instances
              </p>
            </div>

            {/* KPI 3 */}
            <div className="card" style={{ padding: '28px' }}>
              <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'flex-start' }}>
                <span className="caption">AWAITING BANK NODES</span>
                <div style={{ width: '36px', height: '36px', borderRadius: '50%', backgroundColor: 'rgba(207, 69, 0, 0.1)', display: 'flex', alignItems: 'center', justifyContent: 'center' }}>
                  <Clock size={18} color="var(--warning)" />
                </div>
              </div>
              <div style={{ fontSize: '38px', fontWeight: 500, letterSpacing: '-0.02em', color: 'var(--ink)', margin: '12px 0 4px 0' }}>
                {metrics.sessions_awaiting_participants}
              </div>
              <p className="caption" style={{ color: 'var(--muted)' }}>
                Sessions gathering required inputs
              </p>
            </div>

            {/* KPI 4 */}
            <div className="card" style={{ padding: '28px' }}>
              <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'flex-start' }}>
                <span className="caption">READY FOR COMPUTATION</span>
                <div style={{ width: '36px', height: '36px', borderRadius: '50%', backgroundColor: 'rgba(56, 96, 190, 0.1)', display: 'flex', alignItems: 'center', justifyContent: 'center' }}>
                  <Play size={18} color="var(--link-blue)" />
                </div>
              </div>
              <div style={{ fontSize: '38px', fontWeight: 500, letterSpacing: '-0.02em', color: 'var(--link-blue)', margin: '12px 0 4px 0' }}>
                {metrics.sessions_ready_to_compute}
              </div>
              <p className="caption" style={{ color: 'var(--muted)' }}>
                All participants joined with secret inputs
              </p>
            </div>

            {/* KPI 5 */}
            <div className="card" style={{ padding: '28px' }}>
              <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'flex-start' }}>
                <span className="caption">COMPLETED EVALUATIONS</span>
                <div style={{ width: '36px', height: '36px', borderRadius: '50%', backgroundColor: 'rgba(27, 122, 67, 0.1)', display: 'flex', alignItems: 'center', justifyContent: 'center' }}>
                  <CheckCircle size={18} color="var(--success)" />
                </div>
              </div>
              <div style={{ fontSize: '38px', fontWeight: 500, letterSpacing: '-0.02em', color: 'var(--ink)', margin: '12px 0 4px 0' }}>
                {metrics.completed_computations}
              </div>
              <p className="caption" style={{ color: 'var(--muted)' }}>
                Cryptographic evaluations finalized
              </p>
            </div>

            {/* KPI 6 */}
            <div className="card" style={{ padding: '28px' }}>
              <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'flex-start' }}>
                <span className="caption">VERIFICATIONS PASSED</span>
                <div style={{ width: '36px', height: '36px', borderRadius: '50%', backgroundColor: 'rgba(27, 122, 67, 0.1)', display: 'flex', alignItems: 'center', justifyContent: 'center' }}>
                  <ShieldCheck size={18} color="var(--success)" />
                </div>
              </div>
              <div style={{ fontSize: '38px', fontWeight: 500, letterSpacing: '-0.02em', color: 'var(--success)', margin: '12px 0 4px 0' }}>
                {metrics.verifications_passed}
              </div>
              <p className="caption" style={{ color: 'var(--muted)' }}>
                100% mathematical audit identity match
              </p>
            </div>
          </div>
        </div>
      </section>

      {/* Active Banking Sessions Table */}
      <section className="section-padding" style={{ paddingTop: '16px', paddingBottom: '48px' }}>
        <div className="container">
          <div className="card" style={{ padding: 0, overflow: 'hidden' }}>
            <div style={{ padding: '28px 32px', borderBottom: '1px solid var(--hairline)', display: 'flex', justifyContent: 'space-between', alignItems: 'center', flexWrap: 'wrap', gap: '12px' }}>
              <div>
                <h3 className="title-md">Active Financial Collaboration Sessions</h3>
                <p className="body-sm" style={{ color: 'var(--muted)', marginTop: '4px' }}>
                  Live multi-party computation sessions currently maintained on the C++ backend
                </p>
              </div>

              <button 
                onClick={() => onNavigate('create')} 
                className="btn btn-primary"
                style={{ height: '40px', fontSize: '13px', padding: '0 20px' }}
              >
                + New Collaboration
              </button>
            </div>

            {sessionsList.length === 0 ? (
              <div style={{ padding: '48px 24px', textAlign: 'center' }}>
                <div style={{ width: '56px', height: '56px', borderRadius: '50%', background: 'var(--canvas)', display: 'flex', alignItems: 'center', justifyContent: 'center', margin: '0 auto 16px auto' }}>
                  <Building2 size={24} color="var(--muted)" />
                </div>
                <h4 className="title-sm" style={{ marginBottom: '8px' }}>No Active Collaboration Sessions</h4>
                <p className="body-sm" style={{ color: 'var(--muted)', maxWidth: '440px', margin: '0 auto 20px auto' }}>
                  There are currently no active multi-bank sessions. Initialize a new session to begin privacy-preserving risk computation.
                </p>
                <button 
                  onClick={() => onNavigate('create')} 
                  className="btn btn-primary"
                  style={{ height: '42px', fontSize: '13px' }}
                >
                  Initialize First Bank Session
                </button>
              </div>
            ) : (
              <div style={{ overflowX: 'auto' }}>
                <table className="table" style={{ margin: 0 }}>
                  <thead>
                    <tr>
                      <th>Session Label / ID</th>
                      <th>Join Code</th>
                      <th>Bank Quorum</th>
                      <th>Status</th>
                      <th>Audit Verification</th>
                      <th style={{ textAlign: 'right' }}>Actions</th>
                    </tr>
                  </thead>
                  <tbody>
                    {sessionsList.map(s => {
                      const isFull = s.joined_count >= s.participant_count;
                      return (
                        <tr key={s.session_id}>
                          <td>
                            <div style={{ fontWeight: 700, color: 'var(--ink)' }}>
                              {s.label || 'Cross-Bank Fraud Risk Session'}
                            </div>
                            <div className="caption" style={{ fontFamily: 'monospace', color: 'var(--muted)' }}>
                              {s.session_id}
                            </div>
                          </td>
                          <td>
                            <code style={{ fontSize: '13px', fontWeight: 700, letterSpacing: '1.5px', color: 'var(--ink)', padding: '5px 14px', borderRadius: '999px', background: 'var(--canvas)', border: '1px solid var(--hairline)' }}>
                              {s.join_code}
                            </code>
                          </td>
                          <td>
                            <div style={{ display: 'flex', alignItems: 'center', gap: '6px' }}>
                              <span style={{ fontWeight: 700, color: isFull ? 'var(--success)' : 'var(--ink)' }}>
                                {s.joined_count} / {s.participant_count}
                              </span>
                              <span className="caption">banks</span>
                            </div>
                          </td>
                          <td>
                            {getStatusBadge(s.status)}
                          </td>
                          <td>
                            {s.has_result ? (
                              s.verified ? (
                                <span style={{ display: 'flex', alignItems: 'center', gap: '4px', color: 'var(--success)', fontSize: '12px', fontWeight: 700 }}>
                                  <CheckCircle size={14} /> Passed
                                </span>
                              ) : (
                                <span style={{ display: 'flex', alignItems: 'center', gap: '4px', color: 'var(--error)', fontSize: '12px', fontWeight: 700 }}>
                                  Mismatch
                                </span>
                              )
                            ) : (
                              <span style={{ color: 'var(--muted)', fontSize: '12px' }}>
                                Awaiting Execution
                              </span>
                            )}
                          </td>
                          <td style={{ textAlign: 'right' }}>
                            <button
                              onClick={() => onSelectSession && onSelectSession(s.session_id)}
                              className="btn btn-secondary"
                              style={{ height: '34px', padding: '0 14px', fontSize: '12px' }}
                            >
                              Enter Workspace
                            </button>
                          </td>
                        </tr>
                      );
                    })}
                  </tbody>
                </table>
              </div>
            )}
          </div>
        </div>
      </section>

      {/* Product Architecture & Privacy Guarantees */}
      <section style={{ backgroundColor: 'var(--surface-lifted)', padding: '72px 0', borderTop: '1px solid var(--hairline)', borderBottom: '1px solid var(--hairline)' }}>
        <div className="container">
          <div style={{ marginBottom: '44px', maxWidth: '800px' }}>
            <span className="label-uppercase" style={{ color: 'var(--ink)' }}>ENTERPRISE PRIVACY ASSURANCE</span>
            <h2 className="display-md" style={{ marginTop: '10px', marginBottom: '12px' }}>
              Rigorous Mathematical Privacy Guarantees
            </h2>
            <p className="body-md" style={{ color: 'var(--muted)' }}>
              LASC establishes an impenetrable zero-knowledge computation boundary. Raw transactional data never crosses institutional firewalls.
            </p>
          </div>

          <div style={{ display: 'grid', gridTemplateColumns: 'repeat(auto-fit, minmax(260px, 1fr))', gap: '24px' }}>
            <div className="card" style={{ backgroundColor: 'var(--canvas)', padding: '32px' }}>
              <div style={{ width: '56px', height: '56px', borderRadius: '50%', background: 'var(--surface-white)', border: '1px solid var(--hairline)', display: 'flex', alignItems: 'center', justifyContent: 'center', marginBottom: '20px' }}>
                <Lock size={22} color="var(--ink)" />
              </div>
              <h3 className="title-md" style={{ marginBottom: '10px' }}>Additive Secret Sharing</h3>
              <p className="body-sm" style={{ color: 'var(--muted)' }}>
                Local feature vectors are split into information-theoretically secure pseudo-random shares. No subset of colluding parties can reconstruct original customer data.
              </p>
            </div>

            <div className="card" style={{ backgroundColor: 'var(--canvas)', padding: '32px' }}>
              <div style={{ width: '56px', height: '56px', borderRadius: '50%', background: 'var(--surface-white)', border: '1px solid var(--hairline)', display: 'flex', alignItems: 'center', justifyContent: 'center', marginBottom: '20px' }}>
                <Cpu size={22} color="var(--ink)" />
              </div>
              <h3 className="title-md" style={{ marginBottom: '10px' }}>Beaver Multiplication Triples</h3>
              <p className="body-sm" style={{ color: 'var(--muted)' }}>
                Non-linear collaborative inner products are calculated securely by consuming pre-distributed Beaver triples, safeguarding weights and features throughout execution.
              </p>
            </div>

            <div className="card" style={{ backgroundColor: 'var(--canvas)', padding: '32px' }}>
              <div style={{ width: '56px', height: '56px', borderRadius: '50%', background: 'var(--surface-white)', border: '1px solid var(--hairline)', display: 'flex', alignItems: 'center', justifyContent: 'center', marginBottom: '20px' }}>
                <FileCheck2 size={22} color="var(--ink)" />
              </div>
              <h3 className="title-md" style={{ marginBottom: '10px' }}>Deterministic Feature Ingestion</h3>
              <p className="body-sm" style={{ color: 'var(--muted)' }}>
                Synthetic transaction attributes (amount anomaly, transaction velocity, recipient risk) are deterministically mapped into normalized vectors prior to sharing.
              </p>
            </div>

            <div className="card" style={{ backgroundColor: 'var(--canvas)', padding: '32px' }}>
              <div style={{ width: '56px', height: '56px', borderRadius: '50%', background: 'var(--surface-white)', border: '1px solid var(--hairline)', display: 'flex', alignItems: 'center', justifyContent: 'center', marginBottom: '20px' }}>
                <ShieldCheck size={22} color="var(--ink)" />
              </div>
              <h3 className="title-md" style={{ marginBottom: '10px' }}>Authoritative Verification</h3>
              <p className="body-sm" style={{ color: 'var(--muted)' }}>
                Every collaborative evaluation is audited against an authoritative verification baseline, ensuring absolute mathematical correctness and zero numerical drift.
              </p>
            </div>
          </div>
        </div>
      </section>
    </div>
  );
}
