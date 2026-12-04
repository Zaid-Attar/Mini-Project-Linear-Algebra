import React from 'react';
import { Shield, Lock, Cpu, Server, ArrowRight, CheckCircle, Database } from 'lucide-react';
import MTricolorBar from '../components/MTricolorBar';

export default function HomePage({ onNavigate, session }) {
  return (
    <div>
      {/* Dark Hero Band */}
      <section className="hero-band-dark">
        <div className="container">
          <div style={{ maxWidth: '900px' }}>
            <span className="label-uppercase" style={{ color: 'var(--primary)', letterSpacing: '2px', display: 'block', marginBottom: '16px' }}>
              ACADEMIC DEMONSTRATION PLATFORM
            </span>
            <h1 className="display-xl" style={{ marginBottom: '24px' }}>
              Cross-Bank Privacy-Preserving Fraud Risk Analysis
            </h1>
            <p className="body-md" style={{ color: 'var(--on-dark-soft)', fontSize: '18px', marginBottom: '40px', maxWidth: '760px' }}>
              Enabling financial institutions to jointly compute collaborative fraud-risk scores over finite prime fields <strong style={{ color: '#ffffff' }}>GF(97)</strong> using additive secret sharing and Beaver multiplication triples — without disclosing raw transaction records or customer accounts.
            </p>

            <div style={{ display: 'flex', gap: '16px', flexWrap: 'wrap' }}>
              <button 
                onClick={() => onNavigate(session ? 'workspace' : 'create')} 
                className="btn btn-primary"
              >
                {session ? 'Enter Active Session' : 'Create Demo Session'}
                <ArrowRight size={16} />
              </button>

              <button 
                onClick={() => onNavigate('join')} 
                className="btn btn-secondary-on-dark"
              >
                Join With Code
              </button>

              <button 
                onClick={() => onNavigate('jury')} 
                className="btn btn-secondary-on-dark"
              >
                10-Minute Jury Guide
              </button>
            </div>
          </div>
        </div>
      </section>

      <MTricolorBar />

      {/* High-Level Architecture Section */}
      <section className="section-padding">
        <div className="container">
          <div style={{ marginBottom: '48px', maxWidth: '800px' }}>
            <span className="label-uppercase" style={{ color: 'var(--primary)' }}>SYSTEM ARCHITECTURE</span>
            <h2 className="display-md" style={{ marginTop: '8px', marginBottom: '16px' }}>
              Engineered On The LASC C++17 Cryptographic Core
            </h2>
            <p className="body-md" style={{ color: 'var(--muted)' }}>
              The web layer coordinates multi-tab bank participation while the native C++ backend directly invokes the existing LASC library for all mathematical operations, secret sharing, Beaver triples, and verifications.
            </p>
          </div>

          <div style={{ display: 'grid', gridTemplateColumns: 'repeat(auto-fit, minmax(300px, 1fr))', gap: '24px' }}>
            <div className="card">
              <div style={{ width: '48px', height: '48px', background: 'var(--surface-soft)', display: 'flex', alignItems: 'center', justifyContent: 'center', marginBottom: '20px' }}>
                <Lock size={24} color="var(--primary)" />
              </div>
              <h3 className="title-md" style={{ marginBottom: '12px' }}>Additive Secret Sharing</h3>
              <p className="body-sm" style={{ color: 'var(--muted)' }}>
                Splits sensitive feature vectors into N random shares satisfying <code style={{ color: 'var(--ink)' }}>s₁ + ... + sₙ = x (mod 97)</code>. No single bank can reconstruct the secret without unanimous participation.
              </p>
            </div>

            <div className="card">
              <div style={{ width: '48px', height: '48px', background: 'var(--surface-soft)', display: 'flex', alignItems: 'center', justifyContent: 'center', marginBottom: '20px' }}>
                <Cpu size={24} color="var(--primary)" />
              </div>
              <h3 className="title-md" style={{ marginBottom: '12px' }}>Beaver Multiplication Triples</h3>
              <p className="body-sm" style={{ color: 'var(--muted)' }}>
                Facilitates secure non-linear multiplication over finite fields. Fresh independent triples <code style={{ color: 'var(--ink)' }}>(u, v, w = u·v)</code> are consumed per coordinate product to guarantee information-theoretic privacy.
              </p>
            </div>

            <div className="card">
              <div style={{ width: '48px', height: '48px', background: 'var(--surface-soft)', display: 'flex', alignItems: 'center', justifyContent: 'center', marginBottom: '20px' }}>
                <Server size={24} color="var(--primary)" />
              </div>
              <h3 className="title-md" style={{ marginBottom: '12px' }}>LASC Native C++ Adapter</h3>
              <p className="body-sm" style={{ color: 'var(--muted)' }}>
                Strict architectural separation: algorithms are never duplicated or faked in JavaScript. The C++ REST backend links against <code style={{ color: 'var(--ink)' }}>lasc/lasc.hpp</code> and runs exact arithmetic routines.
              </p>
            </div>

            <div className="card">
              <div style={{ width: '48px', height: '48px', background: 'var(--surface-soft)', display: 'flex', alignItems: 'center', justifyContent: 'center', marginBottom: '20px' }}>
                <CheckCircle size={24} color="var(--primary)" />
              </div>
              <h3 className="title-md" style={{ marginBottom: '12px' }}>Independent Verifier</h3>
              <p className="body-sm" style={{ color: 'var(--muted)' }}>
                Trusted test-mode facility compares secure MPC outputs against independent plaintext baselines. Includes negative test validation to demonstrate mathematical error detection.
              </p>
            </div>
          </div>
        </div>
      </section>

      {/* Feature Engineering Spec Preview */}
      <section style={{ backgroundColor: 'var(--surface-soft)', padding: '64px 0', borderTop: '1px solid var(--hairline)', borderBottom: '1px solid var(--hairline)' }}>
        <div className="container">
          <div style={{ display: 'grid', gridTemplateColumns: 'repeat(auto-fit, minmax(340px, 1fr))', gap: '48px', alignItems: 'center' }}>
            <div>
              <span className="label-uppercase" style={{ color: 'var(--primary)' }}>DETERMINISTIC ENCODING</span>
              <h2 className="display-sm" style={{ marginTop: '8px', marginBottom: '16px' }}>
                Transparent Feature Engineering
              </h2>
              <p className="body-md" style={{ color: 'var(--body)', marginBottom: '24px' }}>
                Raw synthetic transaction fields are deterministically transformed into bounded features in the prime field GF(97):
              </p>

              <div style={{ display: 'flex', flexDirection: 'column', gap: '12px' }} className="body-sm">
                <div style={{ display: 'flex', alignItems: 'center', gap: '12px' }}>
                  <div style={{ width: '6px', height: '6px', backgroundColor: 'var(--primary)' }} />
                  <span><strong>Amount Anomaly:</strong> min(floor(amount / usual_amount), 10)</span>
                </div>
                <div style={{ display: 'flex', alignItems: 'center', gap: '12px' }}>
                  <div style={{ width: '6px', height: '6px', backgroundColor: 'var(--primary)' }} />
                  <span><strong>Transaction Velocity:</strong> min(transactions_last_hour, 10)</span>
                </div>
                <div style={{ display: 'flex', alignItems: 'center', gap: '12px' }}>
                  <div style={{ width: '6px', height: '6px', backgroundColor: 'var(--primary)' }} />
                  <span><strong>New Recipient:</strong> 1 for Yes, 0 for No</span>
                </div>
              </div>
            </div>

            <div style={{ backgroundColor: 'var(--canvas)', border: '1px solid var(--hairline-strong)', padding: '32px' }}>
              <span className="caption">SPECIFICATION SAMPLE BASELINE</span>
              <div style={{ marginTop: '16px', display: 'flex', flexDirection: 'column', gap: '10px', fontFamily: 'monospace', fontSize: '13px' }}>
                <div>Amount: INR 24,000 / Usual: INR 2,000 → Feature: 10</div>
                <div>Frequency: 8 in last hour → Feature: 8</div>
                <div>New Recipient: Yes → Feature: 1</div>
                <div style={{ borderTop: '1px solid var(--hairline)', paddingTop: '10px', color: 'var(--primary)', fontWeight: 700 }}>
                  Bank A Vector x = [10, 8, 1]
                </div>
                <div>Bank B Weights w = [2, 3, 5]</div>
                <div style={{ borderTop: '1px solid var(--hairline)', paddingTop: '10px', color: 'var(--ink)', fontWeight: 700 }}>
                  Plaintext Expected: (10·2) + (8·3) + (1·5) = 49 (mod 97)
                </div>
              </div>
            </div>
          </div>
        </div>
      </section>

      {/* Multi-Tab Participation Notice */}
      <section className="section-padding">
        <div className="container">
          <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'center', flexWrap: 'wrap', gap: '24px' }}>
            <div>
              <span className="label-uppercase" style={{ color: 'var(--primary)' }}>MULTI-BANK SIMULATION</span>
              <h3 className="display-sm" style={{ marginTop: '8px' }}>
                Open In Multiple Browser Tabs Or Network Devices
              </h3>
              <p className="body-md" style={{ color: 'var(--muted)', marginTop: '8px', maxWidth: '640px' }}>
                Simulate Bank A, Bank B, and Bank C in distinct browser tabs or separate laptops connected over LAN to observe live secret-sharing and decentralized synchronization.
              </p>
            </div>

            <button 
              onClick={() => onNavigate('create')} 
              className="btn btn-primary"
            >
              Start New Multi-Bank Session
              <ArrowRight size={16} />
            </button>
          </div>
        </div>
      </section>
    </div>
  );
}
