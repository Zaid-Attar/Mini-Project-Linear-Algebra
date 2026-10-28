import React, { useState, useEffect } from 'react';
import { Play, RefreshCw, AlertCircle, CheckCircle, ShieldCheck } from 'lucide-react';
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

  const currentParticipant = session && session.participants
    ? session.participants.find(p => p.participant_id === participantId)
    : null;

  const isInputSubmitted = currentParticipant ? currentParticipant.has_input : false;
  const canStart = session ? session.can_start : false;

  return (
    <div className="section-padding">
      <div className="container">
        {/* Session Status & Join Info */}
        <SessionStatus session={session} currentParticipantId={participantId} />

        {/* Protocol State Timeline */}
        <ComputationTimeline status={session ? session.status : 'created'} />

        {error && (
          <div style={{ padding: '14px 20px', backgroundColor: 'rgba(220, 38, 38, 0.08)', borderLeft: '4px solid var(--error)', marginBottom: '24px', color: 'var(--error)', fontSize: '14px', display: 'flex', alignItems: 'center', gap: '10px' }}>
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
            />

            {/* Computation Trigger Card */}
            <div className="card" style={{ backgroundColor: canStart ? 'rgba(28, 105, 212, 0.03)' : 'var(--surface-soft)' }}>
              <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'center', marginBottom: '16px' }}>
                <h4 className="title-sm">SMPC PROTOCOL EXECUTION</h4>
                <span className={`badge ${canStart ? 'badge-success' : 'badge-neutral'}`}>
                  {canStart ? 'Preconditions Met' : 'Awaiting Required Inputs'}
                </span>
              </div>

              <p className="body-sm" style={{ color: 'var(--muted)', marginBottom: '20px' }}>
                {canStart 
                  ? 'All required participating banks have joined and submitted local secret inputs. The Beaver-triple private inner product can now be initiated.'
                  : `Waiting for ${session ? session.participant_count : 3} connected banks to submit their respective private inputs before secure execution can proceed.`}
              </p>

              <button
                onClick={handleCompute}
                disabled={!canStart || computing || session.status === 'completed'}
                className="btn btn-primary"
                style={{ width: '100%', height: '52px', fontSize: '15px' }}
              >
                {computing ? (
                  <>
                    <RefreshCw size={18} className="spin" /> Executing LASC Beaver Triples...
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
