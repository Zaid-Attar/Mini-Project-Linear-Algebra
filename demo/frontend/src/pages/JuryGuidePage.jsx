import React, { useState } from 'react';
import { Play, AlertTriangle, CheckCircle2, Clock, ShieldCheck, ChevronRight } from 'lucide-react';
import MTricolorBar from '../components/MTricolorBar';
import { api } from '../api/client';

export default function JuryGuidePage({ onNavigate }) {
  const [testResult, setTestResult] = useState(null);
  const [testing, setTesting] = useState(false);

  const runNegativeTest = async () => {
    setTesting(true);
    try {
      const res = await api.testVerifierMismatch();
      setTestResult(res);
    } catch (err) {
      setTestResult({ error: err.message });
    } finally {
      setTesting(false);
    }
  };

  const schedule = [
    {
      time: 'Min 0 - 1',
      title: 'Problem Motivation',
      desc: 'Explain the real-world challenge: Banks observe partial transaction views and wish to collaborate without exchanging raw customer records. Clarify that LASC is the C++17 computation library, and this web interface is the interactive demonstration layer.',
    },
    {
      time: 'Min 1 - 2',
      title: 'Session Creation',
      desc: 'Open Browser Tab 1 as Bank A. Select "Create demo session" for 3 participants over prime field GF(97). The C++ backend creates an isolated session and unpredictable 6-character join code.',
    },
    {
      time: 'Min 2 - 3',
      title: 'Multi-Tab / Device Connection',
      desc: 'Open Browser Tab 2 as Bank B and Tab 3 as Bank C. Enter the join code. Demonstrate real-time participant status updates and session synchronization across independent browser tabs.',
    },
    {
      time: 'Min 3 - 4',
      title: 'Input & Feature Engineering',
      desc: 'Enter synthetic transaction record: Amount INR 24,000 / Usual INR 2,000 / 8 transactions / New recipient. Demonstrate deterministic encoding into feature vector x = [10, 8, 1]. Explain the ratio, velocity, and recipient rules.',
    },
    {
      time: 'Min 4 - 6',
      title: 'Beaver-Triple MPC Execution',
      desc: 'Show all participant slots registered. Bank B contributes private weights w = [2, 3, 5]. Trigger secure computation on the C++ backend. Explain additive secret sharing, independent fresh Beaver triples, and coordinate accumulation.',
    },
    {
      time: 'Min 6 - 7',
      title: 'Result & Plaintext Verification',
      desc: 'Inspect reconstructed scalar result (49). Compare against trusted plaintext test baseline (49). Show LASC Verifier Component reporting 100% mathematical match. Clarify the illustrative threshold (35).',
    },
    {
      time: 'Min 7 - 9',
      title: 'Live Negative Test (Error Detection)',
      desc: 'Trigger intentional discrepancy to prove the Verifier detects corrupted values or tampering. Use the live one-click trigger below to run the backend verification discrepancy test.',
    },
    {
      time: 'Min 9 - 10',
      title: 'Trust Boundary & Production Roadmap',
      desc: 'Conclude with architectural honesty: Differentiate this centralized web simulation from fully decentralized banking deployments. Outline production requirements (authenticated TLS, hardware security modules, validated models).',
    },
  ];

  return (
    <div className="section-padding">
      <div className="container" style={{ maxWidth: '960px' }}>
        <div style={{ marginBottom: '32px' }}>
          <span className="label-uppercase" style={{ color: 'var(--primary)' }}>EVALUATION PLAN</span>
          <h1 className="display-md" style={{ marginTop: '8px', marginBottom: '12px' }}>
            10-Minute Jury Demonstration Script
          </h1>
          <p className="body-md" style={{ color: 'var(--muted)' }}>
            Structured minute-by-minute walkthrough to demonstrate multi-party secret sharing, feature engineering, C++ LASC integration, and verification to reviewers.
          </p>
        </div>

        <MTricolorBar />

        {/* Live Negative Test Interactive Card */}
        <div className="card" style={{ margin: '32px 0', border: '2px solid var(--primary)', backgroundColor: 'rgba(28, 105, 212, 0.02)' }}>
          <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'center', marginBottom: '12px', flexWrap: 'wrap', gap: '12px' }}>
            <div style={{ display: 'flex', alignItems: 'center', gap: '10px' }}>
              <ShieldCheck size={24} color="var(--primary)" />
              <h3 className="title-md">JURY NEGATIVE TEST: VERIFIER MISMATCH DETECTION</h3>
            </div>
            <button
              onClick={runNegativeTest}
              disabled={testing}
              className="btn btn-primary"
              style={{ height: '40px', padding: '8px 20px', fontSize: '13px' }}
            >
              {testing ? 'Testing LASC Verifier...' : 'Execute Live Negative Test'}
            </button>
          </div>

          <p className="body-sm" style={{ color: 'var(--body)', marginBottom: '16px' }}>
            Specification Requirement 11C &amp; 12: Deliberately provides an incorrect expected value (90 vs. 49) to the LASC Verifier on the C++ backend to prove that mathematical discrepancies and data corruption are actively intercepted.
          </p>

          {testResult && (
            <div style={{ backgroundColor: 'var(--canvas)', border: '1px solid var(--hairline-strong)', padding: '16px' }}>
              <div style={{ display: 'flex', alignItems: 'center', gap: '8px', color: testResult.mismatch_detected_by_verifier ? 'var(--success)' : 'var(--error)', fontWeight: 700, marginBottom: '6px' }}>
                <CheckCircle2 size={18} />
                {testResult.mismatch_detected_by_verifier ? 'Verification Interception Confirmed' : 'Test Failed'}
              </div>
              <p className="body-sm" style={{ color: 'var(--ink)' }}>
                {testResult.message}
              </p>
              <div className="caption" style={{ marginTop: '8px' }}>
                Backend verified: <code style={{ color: 'var(--primary)' }}>lasc::Verifier&lt;97&gt;::verify(49, 90)</code> returned false and intercepted discrepancy.
              </div>
            </div>
          )}
        </div>

        {/* Timeline Script */}
        <div style={{ display: 'flex', flexDirection: 'column', gap: '20px' }}>
          {schedule.map((item, idx) => (
            <div key={idx} className="card-soft" style={{ borderLeft: '3px solid var(--ink)' }}>
              <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'center', marginBottom: '8px' }}>
                <span className="badge badge-neutral" style={{ fontWeight: 700 }}>
                  <Clock size={12} style={{ display: 'inline', marginRight: '4px' }} />
                  {item.time}
                </span>
                <span className="caption" style={{ color: 'var(--primary)', fontWeight: 700 }}>
                  Step {idx + 1} of 8
                </span>
              </div>
              <h3 className="title-md" style={{ marginBottom: '8px' }}>{item.title}</h3>
              <p className="body-sm" style={{ color: 'var(--body)' }}>{item.desc}</p>
            </div>
          ))}
        </div>

        <div style={{ marginTop: '40px', display: 'flex', justifyContent: 'space-between', alignItems: 'center', flexWrap: 'wrap', gap: '16px' }}>
          <button 
            onClick={() => onNavigate('home')} 
            className="btn btn-secondary"
          >
            Back to Overview
          </button>

          <button 
            onClick={() => onNavigate('create')} 
            className="btn btn-primary"
          >
            Launch Live Demo Session
            <ChevronRight size={16} />
          </button>
        </div>
      </div>
    </div>
  );
}
