import React, { useState, useEffect, useCallback } from 'react';
import TopNav from './components/TopNav';
import Footer from './components/Footer';
import HomePage from './pages/HomePage';
import CreateSessionPage from './pages/CreateSessionPage';
import JoinSessionPage from './pages/JoinSessionPage';
import BankWorkspacePage from './pages/BankWorkspacePage';
import UploadPage from './pages/UploadPage';
import JuryGuidePage from './pages/JuryGuidePage';
import SecurityDisclosurePage from './pages/SecurityDisclosurePage';
import { api } from './api/client';

export default function App() {
  const [activeTab, setActiveTab] = useState('home');
  const [session, setSession] = useState(null);
  const [participantId, setParticipantId] = useState('A');
  const [participantToken, setParticipantToken] = useState('');
  const [computationResult, setComputationResult] = useState(null);
  const [initialJoinCode, setInitialJoinCode] = useState('');

  // Check URL parameters for ?join=CODE
  useEffect(() => {
    const params = new URLSearchParams(window.location.search);
    const joinCodeParam = params.get('join');
    if (joinCodeParam) {
      setInitialJoinCode(joinCodeParam);
      setActiveTab('join');
    }
  }, []);

  // Poll session state
  const handleRefreshSession = useCallback(async () => {
    if (!session || !session.session_id) return;
    try {
      const data = await api.getSession(session.session_id);
      setSession(prev => ({ ...prev, ...data }));

      // If status completed and no result yet, fetch result
      if (data.status === 'completed' && !computationResult) {
        try {
          const res = await api.getResult(session.session_id);
          setComputationResult(res);
        } catch (_) {}
      }
    } catch (err) {
      console.warn('Session polling error:', err);
    }
  }, [session, computationResult]);

  // Create Session handler
  const handleCreateSession = async (params) => {
    const resp = await api.createSession(params);
    setSession(resp);
    setParticipantId(resp.participant_id || 'A');
    setParticipantToken(resp.participant_token || '');
    setComputationResult(null);
    setActiveTab('workspace');
    return resp;
  };

  // Join Session handler
  const handleJoinSession = async (joinCode, participantLabel) => {
    const resp = await api.joinSession('', joinCode, participantLabel);
    // Fetch full session details
    // Resp contains participant_id, token, label
    setParticipantId(resp.participant_id);
    setParticipantToken(resp.participant_token);
    setComputationResult(null);

    // Look up session by join code or get session details
    // We can fetch session status
    if (resp.session_id) {
      const sessData = await api.getSession(resp.session_id);
      setSession(sessData);
    } else {
      // In join response, we can also query session
      // For now set session skeleton and refresh
      setSession({
        session_id: 'active_session',
        join_code: joinCode,
        participant_count: 3,
        status: 'joined',
        label: participantLabel,
        participants: [
          { participant_id: resp.participant_id, label: resp.participant_label, status: 'joined', has_input: false }
        ]
      });
    }
    setActiveTab('workspace');
    return resp;
  };

  // Submit Transaction input
  const handleSubmitTransaction = async (txData) => {
    if (!session) return;
    return api.submitTransaction(session.session_id, participantId, txData);
  };

  // Submit Vector input
  const handleSubmitVector = async (vec) => {
    if (!session) return;
    return api.submitVector(session.session_id, participantId, vec);
  };

  // Run Computation
  const handleRunComputation = async () => {
    if (!session) return;
    const computeResp = await api.compute(session.session_id);
    if (computeResp.result) {
      setComputationResult(computeResp.result);
    } else {
      const res = await api.getResult(session.session_id);
      setComputationResult(res);
    }
    return computeResp;
  };

  // Close / Reset Session
  const handleResetSession = async () => {
    if (session && session.session_id) {
      try {
        await api.closeSession(session.session_id);
      } catch (_) {}
    }
    setSession(null);
    setParticipantId('A');
    setParticipantToken('');
    setComputationResult(null);
    setActiveTab('home');
    // Clear URL params
    window.history.pushState({}, document.title, window.location.pathname);
  };

  return (
    <div style={{ minHeight: '100vh', display: 'flex', flexDirection: 'column' }}>
      <TopNav 
        activeTab={activeTab} 
        setActiveTab={setActiveTab}
        session={session}
        onResetSession={handleResetSession}
      />

      <main style={{ flex: 1 }}>
        {activeTab === 'home' && (
          <HomePage onNavigate={setActiveTab} session={session} />
        )}

        {activeTab === 'create' && (
          <CreateSessionPage 
            onCreateSession={handleCreateSession} 
            onNavigate={setActiveTab} 
          />
        )}

        {activeTab === 'join' && (
          <JoinSessionPage 
            onJoinSession={handleJoinSession} 
            onNavigate={setActiveTab} 
            initialCode={initialJoinCode}
          />
        )}

        {activeTab === 'workspace' && (
          <BankWorkspacePage 
            session={session}
            participantId={participantId}
            participantToken={participantToken}
            onRefreshSession={handleRefreshSession}
            onSubmitTransaction={handleSubmitTransaction}
            onSubmitVector={handleSubmitVector}
            onRunComputation={handleRunComputation}
            onCloseSession={handleResetSession}
            computationResult={computationResult}
          />
        )}

        {activeTab === 'batch' && (
          <UploadPage 
            session={session} 
            participantId={participantId} 
          />
        )}

        {activeTab === 'jury' && (
          <JuryGuidePage onNavigate={setActiveTab} />
        )}

        {activeTab === 'security' && (
          <SecurityDisclosurePage onNavigate={setActiveTab} />
        )}
      </main>

      <Footer />
    </div>
  );
}
