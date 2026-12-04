import React, { useState, useEffect } from 'react';
import { Play, RefreshCw, AlertCircle, CheckCircle, ShieldCheck, Lock, Building2, ArrowRight } from 'lucide-react';
import SessionStatus from '../components/SessionStatus';
import ComputationTimeline from '../components/ComputationTimeline';
import ParticipantList from '../components/ParticipantList';
import TransactionForm from '../components/TransactionForm';
import VerificationResult from '../components/VerificationResult';

export default function BankWorkspacePage({
  session,
  participantId,
  participantToken,
  onRefreshSession,
  onSubmitTransaction,
  onSubmitVector,
  onRunComputation,
  onCloseSession,
  computationResult,
  onNavigate,
}) {
  const [computing, setComputing] = useState(false);
  const [error, setError] = useState('');
  const [submittedFeatures, setSubmittedFeatures] = useState(null);

  // Poll session state every 1.5s while active
  useEffect(() => {
    if (!session || session.status === 'closed' || session.status === 'completed') return;
    const interval = setInterval(() => {
      onRefreshSession();
    }, 1500);
    return () => clearInterval(interval);
  }, [session, onRefreshSession]);

  const handleTransactionSubmit = async (txData) => {
    setError('');
    try {
      const resp = await onSubmitTransaction(txData);
      if (resp && resp.features) {
        setSubmittedFeatures(resp.features);
      }
      onRefreshSession();
    } catch (err) {
      setError(err.message);
    }
  };

  const handleVectorSubmit = async (vec) => {
    setError('');
    try {
      const resp = await onSubmitVector(vec);
      if (resp && resp.features) {
        setSubmittedFeatures(resp.features);
      }
      onRefreshSession();
    } catch (err) {
      setError(err.message);
    }
  };

  const handleCompute = async () => {
    setError('');
    setComputing(true);
    try {
      await onRunComputation();
      onRefreshSession();
    } catch (err) {
      setError(err.message);
    } finally {
      setComputing(false);
    }
  };

  if (!session) {
    return (
      <div className="section-padding">
        <div className="container" style={{ maxWidth: '680px' }}>
          <div className="card" style={{ textAlign: 'center', padding: '48px 32px' }}>
            <div style={{ width: '56px', height: '56px', borderRadius: '50%', background: 'var(--canvas)', display: 'flex', alignItems: 'center', justifyContent: 'center', margin: '0 auto 20px auto' }}>
              <Building2 size={28} color="var(--ink)" />
            </div>
            <span className="label-uppercase" style={{ color: 'var(--primary)' }}>COLLABORATIVE WORKSPACE</span>
            <h2 className="display-sm" style={{ marginTop: '8px', marginBottom: '12px' }}>
              No Active Banking Session Selected
            </h2>
            <p className="body-md" style={{ color: 'var(--muted)', marginBottom: '32px' }}>
              To enter the multi-bank secure computation workspace, initialize a new collaboration session or authenticate using an active 6-character session join code.
            </p>

            <div style={{ display: 'flex', justifyContent: 'center', gap: '16px', flexWrap: 'wrap' }}>
              <button 
                onClick={() => onNavigate && onNavigate('create')} 
                className="btn btn-primary"
                style={{ height: '44px', padding: '0 20px' }}
              >
                Initialize New Session
                <ArrowRight size={16} />
              </button>
              <button 
                onClick={() => onNavigate && onNavigate('join')} 
                className="btn btn-secondary"
                style={{ height: '44px', padding: '0 20px' }}
              >
                Join With Code
              </button>
              <button 
                onClick={() => onNavigate && onNavigate('home')} 
                className="btn btn-secondary"
                style={{ height: '44px', padding: '0 20px' }}
              >
                Return to Overview
              </button>
            </div>
          </div>
        </div>
      </div>
    );
  }

  const currentParticipant = session && session.participants
    ? session.participants.find(p => p.participant_id === participantId)
    : null;

  const isInputSubmitted = currentParticipant ? currentParticipant.has_input : false;
  const canStart = session ? session.can_start : false;

  return (
    <div className="section-padding">
      <div className="container">
        {/* Strict Zero-Knowledge Privacy Isolation Banner */}
        <div style={{ 
          backgroundColor: 'var(--surface-white)', 
          border: '1px solid var(--hairline)', 
          borderRadius: '24px',
          boxShadow: 'var(--shadow-nav)',
          padding: '16px 24px', 
          marginBottom: '24px', 
          display: 'flex', 
          alignItems: 'center', 
          justifyContent: 'space-between',
          flexWrap: 'wrap',
          gap: '12px'
        }}>
          <div style={{ display: 'flex', alignItems: 'center', gap: '12px' }}>
            <div style={{ width: '32px', height: '32px', borderRadius: '50%', backgroundColor: 'rgba(243, 115, 56, 0.12)', display: 'flex', alignItems: 'center', justifyContent: 'center', flexShrink: 0 }}>
              <Lock size={16} color="var(--signal-orange)" />
            </div>
            <span className="body-sm" style={{ color: 'var(--ink)' }}>
              <strong>Zero-Knowledge Privacy Boundary:</strong> Raw customer transaction records and private model weights remain strictly isolated within each bank's node. Only blinded additive secret shares participate in multi-party Beaver-triple execution.
            </span>
          </div>
          <span className="badge badge-neutral" style={{ fontSize: '11px', textTransform: 'uppercase' }}>
            C++17 SMPC Core
          </span>
        </div>

        {/* Session Status & Join Info */}
        <SessionStatus session={session} currentParticipantId={participantId} />

        {/* Protocol State Timeline */}
        <ComputationTimeline status={session ? session.status : 'created'} />

        {error && (
          <div style={{ padding: '14px 20px', backgroundColor: 'rgba(200, 30, 30, 0.08)', border: '1px solid rgba(200, 30, 30, 0.25)', borderRadius: '20px', marginBottom: '24px', color: 'var(--error)', fontSize: '14px', display: 'flex', alignItems: 'center', gap: '10px' }}>
            <AlertCircle size={20} />
            {error}
          </div>
        )}

        {/* Computation Result (if available) */}
        {computationResult && (
          <VerificationResult result={computationResult} onReset={onRefreshSession} />
        )}

        <div style={{ display: 'grid', gridTemplateColumns: 'repeat(auto-fit, minmax(360px, 1fr))', gap: '32px', marginBottom: '32px' }}>
          {/* Left Column: Local Input Workspace */}
          <div>
            <TransactionForm 
              participantId={participantId}
              onSubmitTransaction={handleTransactionSubmit}
              onSubmitVector={handleVectorSubmit}
              isSubmitted={isInputSubmitted}
              existingFeatures={submittedFeatures}
            />
          </div>

          {/* Right Column: Multi-Bank Readiness Room */}
          <div>
            <ParticipantList 
              participants={session ? session.participants : []}
              requiredCount={session ? session.participant_count : 3}
              currentParticipantId={participantId}
              sessionStatus={session ? session.status : 'created'}
            />

            {/* Computation Trigger Card */}
            <div className="card" style={{ backgroundColor: canStart ? 'var(--surface-white)' : 'var(--surface-lifted)', boxShadow: canStart ? 'var(--shadow-elevated)' : 'none' }}>
              <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'center', marginBottom: '16px' }}>
                <h4 className="title-sm">SMPC PROTOCOL EXECUTION</h4>
                <span className={`badge ${canStart ? 'badge-success' : 'badge-neutral'}`}>
                  {canStart ? 'Preconditions Met' : 'Awaiting Required Quorum'}
                </span>
              </div>

              <p className="body-sm" style={{ color: 'var(--muted)', marginBottom: '20px' }}>
                {canStart 
                  ? 'All required participating banking nodes have joined and submitted local secret inputs. The Beaver-triple private inner product can now be initiated.'
                  : `Waiting for all ${session ? session.participant_count : 3} connected banks to submit their respective private inputs before secure execution can proceed.`}
              </p>

              <button
                onClick={handleCompute}
                disabled={!canStart || computing || session.status === 'completed'}
                className="btn btn-primary"
                style={{ width: '100%', height: '52px', fontSize: '15px' }}
              >
                {computing ? (
                  <>
                    <RefreshCw size={18} className="spin" /> Executing LASC Beaver Triples on C++ Core...
                  </>
                ) : session.status === 'completed' ? (
                  <>
                    <CheckCircle size={18} /> Protocol Completed (See Results Above)
                  </>
                ) : (
                  <>
                    <Play size={18} /> Run Secure Computation on C++ Core
                  </>
                )}
              </button>
            </div>
          </div>
        </div>
      </div>
    </div>
  );
}
