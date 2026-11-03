#!/usr/bin/env python3
"""
LASC Distributed Party Node (for Secondary Laptops in Terminal Mode)
Connects to the Coordinator Server over Wi-Fi, receives private shares,
performs Beaver-triple local operations, and collaborates to compute results.
"""

import sys
import os
import time
import json
import urllib.request
import urllib.parse
import argparse

class TerminalColors:
    HEADER = '\033[95m'
    BLUE = '\033[94m'
    CYAN = '\033[96m'
    GREEN = '\033[92m'
    YELLOW = '\033[93m'
    RED = '\033[91m'
    BOLD = '\033[1m'
    ENDC = '\033[0m'

def log(msg: str, color: str = ""):
    print(f"{color}{msg}{TerminalColors.ENDC}", flush=True)

def http_post(url: str, data: dict) -> dict:
    req = urllib.request.Request(
        url,
        data=json.dumps(data).encode("utf-8"),
        headers={"Content-Type": "application/json"}
    )
    with urllib.request.urlopen(req) as resp:
        return json.loads(resp.read().decode("utf-8"))

def http_get(url: str) -> dict:
    with urllib.request.urlopen(url) as resp:
        return json.loads(resp.read().decode("utf-8"))

def main():
    parser = argparse.ArgumentParser(description="LASC Distributed MPC Node")
    parser.add_argument("--host", default="localhost:8080", help="Coordinator address (e.g. 192.168.1.15:8080)")
    parser.add_argument("--party", type=int, default=1, help="Party index (0=Alice, 1=Bob, 2=Charlie)")
    parser.add_argument("--name", default="Bob (Laptop 2)", help="Device / Party display name")
    args = parser.parse_args()

    base_url = f"http://{args.host}"
    party_idx = args.party
    name = args.name

    print("\n" + "=" * 65)
    log(f"   LASC DISTRIBUTED MPC NODE - {name.upper()}", TerminalColors.BOLD + TerminalColors.CYAN)
    print("=" * 65)
    log(f"Connecting to Coordinator at: {base_url}...", TerminalColors.YELLOW)

    try:
        # 1. Join room
        join_payload = {
            "party_index": party_idx,
            "name": name,
            "device": "terminal_node"
        }
        res = http_post(f"{base_url}/api/room/join", join_payload)
        assigned = res.get("assigned_party", party_idx)
        log(f"[+] Successfully joined as Party {assigned} ({res.get('party_name')})", TerminalColors.GREEN)
        log(f"[*] Standing by for computation task from coordinator...", TerminalColors.CYAN)

    except Exception as e:
        log(f"[-] Connection failed: {e}", TerminalColors.RED)
        log("Make sure the coordinator server is running and your laptop is on the same Wi-Fi!", TerminalColors.YELLOW)
        return

    # Polling loop
    last_status = "idle"
    has_submitted_masked = False

    while True:
        try:
            view = http_get(f"{base_url}/api/room/party_view?party={assigned}")
            status = view.get("room_status", "idle")

            if status != last_status:
                log(f"\n[EVENT] Room status changed: {last_status} -> {status}", TerminalColors.HEADER)
                last_status = status
                if status == "idle":
                    has_submitted_masked = False

            if status == "computing" and not has_submitted_masked:
                shares = view.get("private_share")
                beaver_info = view.get("beaver_info")

                if shares and beaver_info:
                    log("\n" + "-" * 50, TerminalColors.BLUE)
                    log(f"📥 Received Private Additive Shares for Party {assigned}:", TerminalColors.BOLD + TerminalColors.GREEN)
                    log(f"   Share A: {shares['share_A']}", TerminalColors.CYAN)
                    log(f"   Share B: {shares['share_B']}", TerminalColors.CYAN)
                    log("   -> Notice: These individual numbers look like completely random noise!", TerminalColors.YELLOW)
                    log("      Without the other laptops' shares, raw secrets are 100% UNREADABLE.\n", TerminalColors.YELLOW)

                    log("⚙️  Performing Local Beaver-Triple Blinding...", TerminalColors.BOLD)
                    p = 97
                    v_len = len(shares['share_A'])
                    d_list = []
                    e_list = []

                    for k in range(v_len):
                        ak = shares['share_A'][k]
                        bk = shares['share_B'][k]
                        uk = beaver_info[k]["u_share"]
                        vk = beaver_info[k]["v_share"]
                        dk = (ak - uk) % p
                        ek = (bk - vk) % p
                        d_list.append(dk)
                        e_list.append(ek)

                    log(f"   Computed masked differences:", TerminalColors.CYAN)
                    log(f"   d_shares: {d_list}", TerminalColors.CYAN)
                    log(f"   e_shares: {e_list}", TerminalColors.CYAN)

                    # Submit masked values to coordinator
                    submit_payload = {
                        "party_index": assigned,
                        "d_list": d_list,
                        "e_list": e_list
                    }
                    http_post(f"{base_url}/api/room/submit_masked", submit_payload)
                    log("📤 Broadcasted masked differences over network to other laptops.\n", TerminalColors.GREEN)
                    has_submitted_masked = True

            elif status == "completed":
                final = view.get("final_result")
                if final and has_submitted_masked:
                    log("=" * 50, TerminalColors.GREEN)
                    log("🎉 MULTI-PARTY COMPUTATION COMPLETED!", TerminalColors.BOLD + TerminalColors.GREEN)
                    log(f"   Reconstructed Result: {final.get('reconstructed')}", TerminalColors.BOLD + TerminalColors.CYAN)
                    log(f"   Plaintext Expected:   {final.get('plaintext_expected')}", TerminalColors.BOLD + TerminalColors.CYAN)
                    log(f"   Verification Status:  {'MATCH [100% Correct]' if final.get('verified') else 'MISMATCH'}", TerminalColors.BOLD + TerminalColors.GREEN)
                    log("=" * 50 + "\n", TerminalColors.GREEN)
                    has_submitted_masked = False  # Ready for next run

            time.sleep(1)

        except KeyboardInterrupt:
            log("\n[!] Exiting node.", TerminalColors.YELLOW)
            break
        except Exception as e:
            time.sleep(2)

if __name__ == "__main__":
    main()
