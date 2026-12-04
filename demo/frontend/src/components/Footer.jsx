import React from 'react';
import MTricolorBar from './MTricolorBar';

export default function Footer() {
  return (
    <footer className="footer">
      <MTricolorBar />
      <div className="container" style={{ marginTop: '40px' }}>
        <div style={{ display: 'grid', gridTemplateColumns: 'repeat(auto-fit, minmax(240px, 1fr))', gap: '40px', marginBottom: '40px' }}>
          <div>
            <h4 className="title-sm" style={{ marginBottom: '16px' }}>LASC PLATFORM</h4>
            <p className="body-sm" style={{ color: 'var(--muted)' }}>
              Linear Algebra Library for Secure Computation. High-performance C++17 cryptographic framework implementing additive secret sharing, Beaver-triple multi-party computation, and decentralized verification.
            </p>
          </div>

          <div>
            <h4 className="title-sm" style={{ marginBottom: '16px' }}>COLLABORATIVE CAPABILITIES</h4>
            <ul style={{ listStyle: 'none', display: 'flex', flexDirection: 'column', gap: '8px' }} className="body-sm">
              <li style={{ color: 'var(--muted)' }}>• Cross-bank syndicate fraud scoring</li>
              <li style={{ color: 'var(--muted)' }}>• Homomorphic secret sharing across N banking nodes</li>
              <li style={{ color: 'var(--muted)' }}>• Private collaborative inner product evaluation</li>
              <li style={{ color: 'var(--muted)' }}>• Authoritative cryptographic verification audit</li>
            </ul>
          </div>

          <div>
            <h4 className="title-sm" style={{ marginBottom: '16px' }}>GOVERNANCE &amp; EVALUATION</h4>
            <p className="body-sm" style={{ color: 'var(--muted)' }}>
              Evaluated with synthetic banking transactions. The computed risk score represents a collaborative mathematical indicator derived without raw account disclosure.
            </p>
          </div>

          <div>
            <h4 className="title-sm" style={{ marginBottom: '16px' }}>ZERO-KNOWLEDGE BOUNDARY</h4>
            <p className="body-sm" style={{ color: 'var(--muted)' }}>
              In operational deployments, each participating bank hosts an isolated containerized node exchanging authenticated cryptographic shares over mTLS.
            </p>
          </div>
        </div>

        <div style={{ borderTop: '1px solid var(--hairline-strong)', paddingTop: '24px', display: 'flex', justifyContent: 'space-between', alignItems: 'center', flexWrap: 'wrap', gap: '16px' }}>
          <div className="caption">
            &copy; 2026 LASC Platform &bull; Privacy-Preserving Collaborative Financial Infrastructure
          </div>
          <div className="caption" style={{ letterSpacing: '1px' }}>
            ENGINEERED WITH C++17 &amp; REACT
          </div>
        </div>
      </div>
    </footer>
  );
}
