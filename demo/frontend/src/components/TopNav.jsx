import React from 'react';
import { Shield, Server, RefreshCw } from 'lucide-react';

export default function TopNav({ activeTab, setActiveTab, session, onResetSession }) {
  return (
    <nav className="top-nav" aria-label="Main Navigation">
      <div style={{ display: 'flex', alignItems: 'center', gap: '20px' }}>
        {/* Engineered Precision Emblem */}
        <div 
          onClick={() => setActiveTab('home')}
          style={{ 
            display: 'flex', 
            alignItems: 'center', 
            gap: '12px', 
            cursor: 'pointer' 
          }}
        >
          <div style={{
            width: '36px',
            height: '36px',
            borderRadius: '50%',
            background: 'conic-gradient(#ffffff 0deg 90deg, #1c69d4 90deg 180deg, #ffffff 180deg 270deg, #1c69d4 270deg 360deg)',
            border: '2px solid #262626',
            boxSizing: 'border-box'
          }} />
          <div>
            <div style={{ fontSize: '15px', fontWeight: 700, letterSpacing: '1px', color: 'var(--ink)' }}>
              LASC
            </div>
            <div style={{ fontSize: '10px', fontWeight: 400, letterSpacing: '0.8px', color: 'var(--muted)', textTransform: 'uppercase' }}>
              Secure Multi-Party Computation
            </div>
          </div>
        </div>

        <ul className="nav-links" style={{ marginLeft: '24px' }}>
          <li>
            <span 
              className={`nav-link ${activeTab === 'home' ? 'active' : ''}`}
              onClick={() => setActiveTab('home')}
            >
              Overview
            </span>
          </li>
          <li>
            <span 
              className={`nav-link ${activeTab === 'workspace' || activeTab === 'create' || activeTab === 'join' ? 'active' : ''}`}
              onClick={() => setActiveTab(session ? 'workspace' : 'create')}
            >
              Bank Session
            </span>
          </li>
          <li>
            <span 
              className={`nav-link ${activeTab === 'batch' ? 'active' : ''}`}
              onClick={() => setActiveTab('batch')}
            >
              Batch Uploads
            </span>
          </li>
          <li>
            <span 
              className={`nav-link ${activeTab === 'jury' ? 'active' : ''}`}
              onClick={() => setActiveTab('jury')}
            >
              Jury Rehearsal
            </span>
          </li>
          <li>
            <span 
              className={`nav-link ${activeTab === 'security' ? 'active' : ''}`}
              onClick={() => setActiveTab('security')}
            >
              Trust Boundary
            </span>
          </li>
        </ul>
      </div>

      <div style={{ display: 'flex', alignItems: 'center', gap: '16px' }}>
        {session ? (
          <div style={{ display: 'flex', alignItems: 'center', gap: '12px' }}>
            <span className="badge badge-primary">
              Session: {session.session_id.substring(0, 8)}
            </span>
            <span className="badge badge-neutral">
              Code: {session.join_code}
            </span>
            <button 
              onClick={onResetSession}
              className="btn btn-secondary" 
              style={{ height: '36px', padding: '6px 14px', fontSize: '12px' }}
              title="Close or reset session"
            >
              Reset
            </button>
          </div>
        ) : (
          <button 
            onClick={() => setActiveTab('create')}
            className="btn btn-primary"
            style={{ height: '38px', padding: '8px 20px', fontSize: '13px' }}
          >
            Create Session
          </button>
        )}
      </div>
    </nav>
  );
}
