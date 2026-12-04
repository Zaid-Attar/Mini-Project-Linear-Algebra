import React from 'react';

export default function MTricolorBar() {
  return (
    <div className="m-stripe-divider" role="presentation">
      <svg
        width="100%"
        height="18"
        viewBox="0 0 1200 18"
        preserveAspectRatio="none"
        style={{ display: 'block' }}
      >
        <path
          d="M 0 14 Q 600 -4 1200 14"
          fill="none"
          stroke="#F37338"
          strokeWidth="1.25"
          strokeOpacity="0.65"
        />
      </svg>
    </div>
  );
}
