import React from 'react';

export default function Footer() {
  return (
    <footer className="footer">
      <div className="container">
        <h2
          className="display-md"
          style={{
            color: '#FFFFFF',
            marginBottom: '48px',
            maxWidth: '640px',
            fontWeight: 500,
            letterSpacing: '-0.02em',
          }}
        >
          Collaborative financial intelligence built on verifiable privacy.
        </h2>

        <div style={{ display: 'grid', gridTemplateColumns: 'repeat(auto-fit, minmax(220px, 1fr))', gap: '40px', marginBottom: '48px' }}>
          <div>
            <h4 className="title-sm" style={{ marginBottom: '16px', color: '#9A9A9A', textTransform: 'uppercase', letterSpacing: '0.04em' }}>
              LASC PLATFORM
            </h4>
            <p className="body-sm" style={{ color: 'rgba(255, 255, 255, 0.85)' }}>
              Linear Algebra Library for Secure Computation. High-performance C++17 cryptographic framework implementing additive secret sharing, Beaver-triple multi-party computation, and decentralized verification.
            </p>
          </div>

          <div>
            <h4 className="title-sm" style={{ marginBottom: '16px', color: '#9A9A9A', textTransform: 'uppercase', letterSpacing: '0.04em' }}>
              COLLABORATIVE CAPABILITIES
            </h4>
            <ul style={{ listStyle: 'none', display: 'flex', flexDirection: 'column', gap: '10px' }} className="body-sm">
              <li style={{ color: 'rgba(255, 255, 255, 0.85)' }}>Cross-bank syndicate fraud scoring</li>
              <li style={{ color: 'rgba(255, 255, 255, 0.85)' }}>Homomorphic secret sharing across N banking nodes</li>
              <li style={{ color: 'rgba(255, 255, 255, 0.85)' }}>Private collaborative inner product evaluation</li>
              <li style={{ color: 'rgba(255, 255, 255, 0.85)' }}>Authoritative cryptographic verification audit</li>
            </ul>
          </div>

          <div>
            <h4 className="title-sm" style={{ marginBottom: '16px', color: '#9A9A9A', textTransform: 'uppercase', letterSpacing: '0.04em' }}>
              GOVERNANCE &amp; EVALUATION
            </h4>
            <p className="body-sm" style={{ color: 'rgba(255, 255, 255, 0.85)' }}>
              Evaluated with synthetic banking transactions. The computed risk score represents a collaborative mathematical indicator derived without raw account disclosure.
            </p>
          </div>

          <div>
            <h4 className="title-sm" style={{ marginBottom: '16px', color: '#9A9A9A', textTransform: 'uppercase', letterSpacing: '0.04em' }}>
              ZERO-KNOWLEDGE BOUNDARY
            </h4>
            <p className="body-sm" style={{ color: 'rgba(255, 255, 255, 0.85)' }}>
              In operational deployments, each participating bank hosts an isolated containerized node exchanging authenticated cryptographic shares over mTLS.
            </p>
          </div>
        </div>

        <div style={{ borderTop: '1px solid rgba(255, 255, 255, 0.28)', paddingTop: '24px', display: 'flex', justifyContent: 'space-between', alignItems: 'center', flexWrap: 'wrap', gap: '16px' }}>
          <div className="caption" style={{ color: 'rgba(255, 255, 255, 0.65)' }}>
            &copy; 2026 LASC Platform &bull; Privacy-Preserving Collaborative Financial Infrastructure
          </div>
          <div className="caption" style={{ letterSpacing: '0.04em', color: 'rgba(255, 255, 255, 0.65)' }}>
            ENGINEERED WITH C++17 &amp; REACT
          </div>
        </div>
      </div>
    </footer>
  );
}
