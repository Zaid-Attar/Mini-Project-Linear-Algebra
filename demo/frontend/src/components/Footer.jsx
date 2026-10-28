import React from 'react';
import MTricolorBar from './MTricolorBar';

export default function Footer() {
  return (
    <footer className="footer">
      <MTricolorBar />
      <div className="container" style={{ marginTop: '40px' }}>
        <div style={{ display: 'grid', gridTemplateColumns: 'repeat(auto-fit, minmax(240px, 1fr))', gap: '40px', marginBottom: '40px' }}>
          <div>
            <h4 className="title-sm" style={{ marginBottom: '16px' }}>LASC ARCHITECTURE</h4>
            <p className="body-sm" style={{ color: 'var(--muted)' }}>
              Linear Algebra Library for Secure Computation. C++17 header-only library implementing finite-field arithmetic over GF(97), Gaussian elimination, additive secret sharing, and Beaver-triple SMPC.
            </p>
          </div>

          <div>
            <h4 className="title-sm" style={{ marginBottom: '16px' }}>SCENARIO SPECIFICATION</h4>
            <ul style={{ listStyle: 'none', display: 'flex', flexDirection: 'column', gap: '8px' }} className="body-sm">
              <li style={{ color: 'var(--muted)' }}>• Cross-bank fraud-risk scoring</li>
              <li style={{ color: 'var(--muted)' }}>• Additive secret sharing across N parties</li>
              <li style={{ color: 'var(--muted)' }}>• Private inner product &lt;x, w&gt; (mod 97)</li>
              <li style={{ color: 'var(--muted)' }}>• Verifier module baseline comparison</li>
            </ul>
          </div>

          <div>
            <h4 className="title-sm" style={{ marginBottom: '16px' }}>ACADEMIC DISCLAIMER</h4>
            <p className="body-sm" style={{ color: 'var(--muted)' }}>
              This is an academic research prototype using synthetic data. A computed score is an illustrative mathematical indicator, not proof of financial fraud or a production bank risk decision.
            </p>
          </div>

          <div>
            <h4 className="title-sm" style={{ marginBottom: '16px' }}>TRUST BOUNDARY</h4>
            <p className="body-sm" style={{ color: 'var(--muted)' }}>
              This web interface provides a multi-bank simulation layer. In production, each participant operates an independent cryptographic node communicating over authenticated TLS.
            </p>
          </div>
        </div>

        <div style={{ borderTop: '1px solid var(--hairline-strong)', paddingTop: '24px', display: 'flex', justifyContent: 'space-between', alignItems: 'center', flexWrap: 'wrap', gap: '16px' }}>
          <div className="caption">
            © 2026 LASC Project Team • Cross-Bank Privacy-Preserving Fraud Risk Analysis
          </div>
          <div className="caption" style={{ letterSpacing: '1px' }}>
            ENGINEERED WITH C++17 &amp; REACT
          </div>
        </div>
      </div>
    </footer>
  );
}
