import React from 'react';

export default function TopNav({ activeTab, setActiveTab, session, onResetSession }) {
  return (
    <div className="top-nav-shell">
      <nav className="top-nav" aria-label="Main Navigation">
        <div style={{ display: 'flex', alignItems: 'center', gap: '20px', flexWrap: 'wrap' }}>
          {/* Brand Title */}
          <div 
            onClick={() => setActiveTab('home')}
            style={{ 
              display: 'flex', 
              alignItems: 'center', 
              gap: '12px', 
              cursor: 'pointer' 
            }}
          >
            <div>
              <div style={{ fontSize: '16px', fontWeight: 700, letterSpacing: '-0.02em', color: 'var(--ink)', lineHeight: 1.1 }}>
                LASC
              </div>
              <div style={{ fontSize: '10px', fontWeight: 500, letterSpacing: '0.04em', color: 'var(--muted)', textTransform: 'uppercase' }}>
                Financial Privacy Collaboration
              </div>
            </div>
          </div>

          <ul className="nav-links" style={{ marginLeft: '16px' }}>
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
                Bank Sessions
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
          </ul>
        </div>

        <div style={{ display: 'flex', alignItems: 'center', gap: '12px', flexWrap: 'wrap' }}>
          {session ? (
            <div style={{ display: 'flex', alignItems: 'center', gap: '10px', flexWrap: 'wrap' }}>
              <span className="badge badge-primary">
                Session: {session.session_id ? session.session_id.substring(0, 8) : 'Active'}
              </span>
              <span className="badge badge-neutral">
                Code: {session.join_code}
              </span>
              <button 
                onClick={onResetSession}
                className="btn btn-secondary" 
                style={{ height: '40px', padding: '6px 18px', fontSize: '13px' }}
                title="Close or reset session"
              >
                Reset Session
              </button>
            </div>
          ) : (
            <button 
              onClick={() => setActiveTab('create')}
              className="btn btn-primary"
              style={{ height: '42px', padding: '8px 22px', fontSize: '14px' }}
            >
              Create Session
            </button>
          )}
        </div>
      </nav>
    </div>
  );
}
