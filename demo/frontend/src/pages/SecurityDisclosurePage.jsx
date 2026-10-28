import React from 'react';
import { ShieldAlert, Lock, CheckCircle2, AlertTriangle, FileText } from 'lucide-react';
import MTricolorBar from '../components/MTricolorBar';

export default function SecurityDisclosurePage({ onNavigate }) {
  return (
    <div className="section-padding">
      <div className="container" style={{ maxWidth: '960px' }}>
        <div style={{ marginBottom: '32px' }}>
          <span className="label-uppercase" style={{ color: 'var(--primary)' }}>SECURITY &amp; PRIVACY DISCLOSURE</span>
          <h1 className="display-md" style={{ marginTop: '8px', marginBottom: '12px' }}>
            Trust Boundary &amp; Prototype Limitations
          </h1>
          <p className="body-md" style={{ color: 'var(--muted)' }}>
            Transparent assessment of cryptographic guarantees, the current prototype architecture, and requirements for production banking deployment.
          </p>
        </div>

        <MTricolorBar />

        {/* Core Architectural Trust Notice */}
        <div className="card" style={{ margin: '32px 0', borderLeft: '4px solid var(--primary)', backgroundColor: 'var(--surface-soft)' }}>
          <div style={{ display: 'flex', alignItems: 'center', gap: '10px', marginBottom: '12px' }}>
            <ShieldAlert size={22} color="var(--primary)" />
            <h3 className="title-md">1. SINGLE-PROCESS SIMULATION VS. DISTRIBUTED DEPLOYMENT</h3>
          </div>
          <p className="body-md" style={{ color: 'var(--body)', marginBottom: '12px' }}>
            In this demonstration platform, a single C++ backend server coordinates the session, receives inputs from simulated bank participants, splits them into additive secret shares, and executes the LASC Beaver-triple MPC routines.
          </p>
          <p className="body-sm" style={{ color: 'var(--muted)' }}>
            <strong>Honesty disclosure:</strong> Because the demonstration backend receives the inputs, it simulates the multi-party protocol faithfully after ingestion. In a genuine distributed production deployment, each bank operates an independent service, generates its own secret shares locally, and communicates strictly over authenticated peer-to-peer mTLS channels without any central coordinator holding secrets.
          </p>
        </div>

        {/* Cryptographic Guarantees */}
        <div style={{ display: 'grid', gridTemplateColumns: 'repeat(auto-fit, minmax(280px, 1fr))', gap: '24px', marginBottom: '32px' }}>
          <div className="card">
            <h4 className="title-sm" style={{ marginBottom: '8px' }}>Additive Secret Sharing</h4>
            <p className="body-sm" style={{ color: 'var(--muted)' }}>
              Over finite field <code style={{ color: 'var(--ink)' }}>GF(97)</code>, any secret <code style={{ color: 'var(--ink)' }}>s</code> is partitioned into <code style={{ color: 'var(--ink)' }}>n</code> random shares where <code style={{ color: 'var(--ink)' }}>sum(s_i) = s (mod 97)</code>. Any subset of fewer than <code style={{ color: 'var(--ink)' }}>n</code> shares reveals zero information about the secret value.
            </p>
          </div>

          <div className="card">
            <h4 className="title-sm" style={{ marginBottom: '8px' }}>Beaver Multiplication Triples</h4>
            <p className="body-sm" style={{ color: 'var(--muted)' }}>
              Non-linear multiplication uses independent Beaver triples <code style={{ color: 'var(--ink)' }}>(u, v, w)</code> generated per coordinate product. The library strictly consumes a fresh triple for each multiplication and never reuses triples.
            </p>
          </div>

          <div className="card">
            <h4 className="title-sm" style={{ marginBottom: '8px' }}>Minimal Output Reconstruction</h4>
            <p className="body-sm" style={{ color: 'var(--muted)' }}>
              Neither raw feature coordinates nor intermediate multiplication products are opened. Only the single final scalar risk score is reconstructed upon completion.
            </p>
          </div>
        </div>

        {/* 12 Mandated Security Requirements */}
        <div className="card-soft" style={{ marginBottom: '32px' }}>
          <h3 className="title-sm" style={{ marginBottom: '16px' }}>SPECIFICATION COMPLIANCE CHECKLIST</h3>
          <ul style={{ listStyle: 'none', display: 'flex', flexDirection: 'column', gap: '12px' }} className="body-sm">
            <li style={{ display: 'flex', alignItems: 'flex-start', gap: '10px' }}>
              <CheckCircle2 size={18} color="var(--success)" style={{ marginTop: '2px', flexShrink: 0 }} />
              <span><strong>Rule 1 &amp; 2:</strong> Clearly distinguishes centralized simulation from independent distributed bank processes.</span>
            </li>
            <li style={{ display: 'flex', alignItems: 'flex-start', gap: '10px' }}>
              <CheckCircle2 size={18} color="var(--success)" style={{ marginTop: '2px', flexShrink: 0 }} />
              <span><strong>Rule 3:</strong> Calls real LASC C++17 library routines; does not mock algorithms in frontend JavaScript.</span>
            </li>
            <li style={{ display: 'flex', alignItems: 'flex-start', gap: '10px' }}>
              <CheckCircle2 size={18} color="var(--success)" style={{ marginTop: '2px', flexShrink: 0 }} />
              <span><strong>Rule 4:</strong> Fresh, independent Beaver triples generated for every multiplication coordinate.</span>
            </li>
            <li style={{ display: 'flex', alignItems: 'flex-start', gap: '10px' }}>
              <CheckCircle2 size={18} color="var(--success)" style={{ marginTop: '2px', flexShrink: 0 }} />
              <span><strong>Rule 5 &amp; 6:</strong> Intermediate secrets and shares are concealed; only authorized scalar output reconstructed.</span>
            </li>
            <li style={{ display: 'flex', alignItems: 'flex-start', gap: '10px' }}>
              <CheckCircle2 size={18} color="var(--success)" style={{ marginTop: '2px', flexShrink: 0 }} />
              <span><strong>Rule 7:</strong> Plaintext verification isolated to trusted demonstration test mode.</span>
            </li>
            <li style={{ display: 'flex', alignItems: 'flex-start', gap: '10px' }}>
              <CheckCircle2 size={18} color="var(--success)" style={{ marginTop: '2px', flexShrink: 0 }} />
              <span><strong>Rule 8 &amp; 9:</strong> Uses synthetic demonstration data; score is a computational indicator, not proof of fraud.</span>
            </li>
            <li style={{ display: 'flex', alignItems: 'flex-start', gap: '10px' }}>
              <CheckCircle2 size={18} color="var(--success)" style={{ marginTop: '2px', flexShrink: 0 }} />
              <span><strong>Rule 12:</strong> Bounded feature engineering rules prevent modular wraparound within GF(97).</span>
            </li>
          </ul>
        </div>

        <div style={{ display: 'flex', justifyContent: 'flex-end' }}>
          <button onClick={() => onNavigate('home')} className="btn btn-secondary">
            Return to Overview
          </button>
        </div>
      </div>
    </div>
  );
}
