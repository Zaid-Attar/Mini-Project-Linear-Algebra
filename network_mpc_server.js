// =============================================================================
// LASC: Linear Algebra Library for Secure Computation
// 2-Party Distributed Network MPC Coordinator (Zero External Dependencies)
// =============================================================================

const http = require('http');
const os = require('os');
const fs = require('fs');
const path = require('path');

const PORT = 3000;
const P = 97n; // Field modulus

function modP(v) {
  let r = BigInt(v) % P;
  return r < 0n ? r + P : r;
}

function addMod(a, b) {
  return (modP(a) + modP(b)) % P;
}

function mulMod(a, b) {
  return (modP(a) * modP(b)) % P;
}

// Global Session State
let session = {
  id: "MPC-SESSION-" + Math.floor(Math.random() * 9000 + 1000),
  user1: { connected: false, name: "User 1 (Clinic / Patient)", submitted: false, shares: null, rawLen: 0 },
  user2: { connected: false, name: "User 2 (Hospital / Lab)", submitted: false, shares: null, rawLen: 0 },
  computed: false,
  operation: "inner_product", // "inner_product" or "addition"
  result: null,
  expected: null,
  logs: []
};

function addLog(msg) {
  const ts = new Date().toLocaleTimeString();
  session.logs.push(`[${ts}] ${msg}`);
  console.log(`[${ts}] ${msg}`);
}

function computeMPC() {
  if (!session.user1.submitted || !session.user2.submitted) return;

  addLog(`Both User 1 and User 2 submitted their additive shares across the network.`);
  addLog(`Starting privacy-preserving linear algebra operations over GF(97)...`);

  const u1_shares = session.user1.shares; // 3 shares of vector
  const u2_shares = session.user2.shares; // 3 shares of vector

  const len = u1_shares[0].length;
  if (u2_shares[0].length !== len) {
    session.result = { error: "Dimension mismatch between User 1 and User 2 vectors!" };
    session.computed = true;
    return;
  }

  if (session.operation === "addition") {
    // Share-wise addition across 3 nodes
    let sumShares = [[], [], []];
    for (let i = 0; i < 3; ++i) {
      for (let k = 0; k < len; ++k) {
        sumShares[i].push(addMod(u1_shares[i][k], u2_shares[i][k]));
      }
    }
    // Reconstruct
    let reconstructedVec = [];
    for (let k = 0; k < len; ++k) {
      let cellSum = 0n;
      for (let i = 0; i < 3; ++i) {
        cellSum = addMod(cellSum, sumShares[i][k]);
      }
      reconstructedVec.push(Number(cellSum));
    }
    session.result = {
      type: "addition",
      vector: reconstructedVec,
      text: `Reconstructed Sum Vector = [${reconstructedVec.join(', ')}] mod 97`
    };
  } else {
    // Private Inner Product
    // Each node computes share terms locally:
    let crossTermSum = 0n;
    for (let i = 0; i < 3; ++i) {
      for (let j = 0; j < 3; ++j) {
        for (let k = 0; k < len; ++k) {
          crossTermSum = addMod(crossTermSum, mulMod(u1_shares[i][k], u2_shares[j][k]));
        }
      }
    }
    const finalScore = Number(crossTermSum);
    const threshold = 50;
    const diagnosis = finalScore >= threshold 
      ? "HIGH RISK (Emergency Consultation Recommended)" 
      : "LOW/MODERATE RISK (Routine Health Monitoring)";

    session.result = {
      type: "inner_product",
      score: finalScore,
      threshold: threshold,
      diagnosis: diagnosis,
      text: `Secure Inner Product <X, Y> mod 97 = ${finalScore}`
    };
  }

  session.computed = true;
  addLog(`Secure computation completed. Output: ${JSON.stringify(session.result)}`);
}

// HTTP Server
const server = http.createServer((req, res) => {
  res.setHeader('Access-Control-Allow-Origin', '*');
  res.setHeader('Access-Control-Allow-Methods', 'GET, POST, OPTIONS');
  res.setHeader('Access-Control-Allow-Headers', 'Content-Type');

  if (req.method === 'OPTIONS') {
    res.writeHead(204);
    res.end();
    return;
  }

  const parsedUrl = new URL(req.url, `http://${req.headers.host}`);
  const pathname = parsedUrl.pathname;

  // Serve Main Client Webpage
  if (pathname === '/' || pathname === '/index.html') {
    const htmlPath = path.join(__dirname, 'network_client.html');
    fs.readFile(htmlPath, 'utf8', (err, data) => {
      if (err) {
        res.writeHead(500, { 'Content-Type': 'text/plain' });
        res.end("Error loading network_client.html: " + err.message);
      } else {
        res.writeHead(200, { 'Content-Type': 'text/html' });
        res.end(data);
      }
    });
    return;
  }

  // API: Get Current Status
  if (pathname === '/api/status' && req.method === 'GET') {
    res.writeHead(200, { 'Content-Type': 'application/json' });
    res.end(JSON.stringify(session));
    return;
  }

  // API: Connect / Register Role
  if (pathname === '/api/connect' && req.method === 'POST') {
    let body = '';
    req.on('data', chunk => { body += chunk; });
    req.on('end', () => {
      try {
        const data = JSON.parse(body);
        if (data.role === 'user1') {
          session.user1.connected = true;
          addLog("User 1 connected from " + req.socket.remoteAddress);
        } else if (data.role === 'user2') {
          session.user2.connected = true;
          addLog("User 2 connected from " + req.socket.remoteAddress);
        }
        res.writeHead(200, { 'Content-Type': 'application/json' });
        res.end(JSON.stringify({ ok: true, session }));
      } catch (e) {
        res.writeHead(400, { 'Content-Type': 'application/json' });
        res.end(JSON.stringify({ error: e.message }));
      }
    });
    return;
  }

  // API: Submit Shares
  if (pathname === '/api/submit' && req.method === 'POST') {
    let body = '';
    req.on('data', chunk => { body += chunk; });
    req.on('end', () => {
      try {
        const data = JSON.parse(body);
        const role = data.role;
        const shares = data.shares; // 3 share vectors
        session.operation = data.operation || "inner_product";

        if (role === 'user1') {
          session.user1.shares = shares;
          session.user1.submitted = true;
          session.user1.rawLen = shares[0].length;
          addLog(`User 1 submitted 3 additive shares for vector of length ${session.user1.rawLen}`);
        } else if (role === 'user2') {
          session.user2.shares = shares;
          session.user2.submitted = true;
          session.user2.rawLen = shares[0].length;
          addLog(`User 2 submitted 3 additive shares for vector of length ${session.user2.rawLen}`);
        }

        computeMPC();

        res.writeHead(200, { 'Content-Type': 'application/json' });
        res.end(JSON.stringify({ ok: true, session }));
      } catch (e) {
        res.writeHead(400, { 'Content-Type': 'application/json' });
        res.end(JSON.stringify({ error: e.message }));
      }
    });
    return;
  }

  // API: Reset Session
  if (pathname === '/api/reset' && req.method === 'POST') {
    session = {
      id: "MPC-SESSION-" + Math.floor(Math.random() * 9000 + 1000),
      user1: { connected: session.user1.connected, name: "User 1 (Clinic / Patient)", submitted: false, shares: null, rawLen: 0 },
      user2: { connected: session.user2.connected, name: "User 2 (Hospital / Lab)", submitted: false, shares: null, rawLen: 0 },
      computed: false,
      operation: "inner_product",
      result: null,
      expected: null,
      logs: []
    };
    addLog("Session reset by client request.");
    res.writeHead(200, { 'Content-Type': 'application/json' });
    res.end(JSON.stringify({ ok: true, session }));
    return;
  }

  res.writeHead(404, { 'Content-Type': 'text/plain' });
  res.end("Not Found");
});

// Detect network IPs
function getLocalIPs() {
  const nets = os.networkInterfaces();
  const results = [];
  for (const name of Object.keys(nets)) {
    for (const net of nets[name]) {
      if (net.family === 'IPv4' && !net.internal) {
        results.push(net.address);
      }
    }
  }
  return results;
}

server.listen(PORT, '0.0.0.0', () => {
  const ips = getLocalIPs();
  console.log("\n======================================================================");
  console.log("   LASC 2-PARTY DISTRIBUTED NETWORK MPC SERVER RUNNING");
  console.log("======================================================================");
  console.log(`Local Access (Laptop 1):    http://localhost:${PORT}`);
  if (ips.length > 0) {
    ips.forEach(ip => {
      console.log(`Network Access (Laptop 2):  http://${ip}:${PORT}`);
    });
  } else {
    console.log(`Network Access (Laptop 2):  http://<YOUR_IP>:${PORT}`);
  }
  console.log("======================================================================\n");
});
