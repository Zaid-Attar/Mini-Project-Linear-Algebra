"""
Core Mathematical Protocol for Multi-Party Computation & Zero-Knowledge Sharing.
Implements finite field arithmetic mod P, additive secret sharing,
and Donald Beaver's interactive multiplication protocol.
"""

import random
from typing import List, Tuple, Dict, Any

DEFAULT_P = 97

def mod_inv(a: int, p: int = DEFAULT_P) -> int:
    """Multiplicative inverse modulo prime p using Extended Euclidean Algorithm."""
    a = a % p
    if a == 0:
        raise ZeroDivisionError("Cannot invert zero in finite field")
    t, new_t = 0, 1
    r, new_r = p, a
    while new_r != 0:
        q = r // new_r
        t, new_t = new_t, t - q * new_t
        r, new_r = new_r, r - q * new_r
    if r > 1:
        raise ValueError("Element is not invertible")
    if t < 0:
        t += p
    return t

def share_scalar(secret: int, n: int, p: int = DEFAULT_P) -> List[int]:
    """Splits scalar into n additive shares mod p."""
    if n < 2:
        raise ValueError("Must have at least 2 parties")
    secret = secret % p
    shares = [random.randint(0, p - 1) for _ in range(n - 1)]
    final_share = (secret - sum(shares)) % p
    shares.append(final_share)
    return shares

def reconstruct_scalar(shares: List[int], p: int = DEFAULT_P) -> int:
    """Reconstructs scalar from shares mod p."""
    return sum(shares) % p

def share_vector(vec: List[int], n: int, p: int = DEFAULT_P) -> List[List[int]]:
    """Splits vector of length L into n share-vectors of length L."""
    length = len(vec)
    shares = [[] for _ in range(n)]
    for elem in vec:
        elem_shares = share_scalar(elem, n, p)
        for i in range(n):
            shares[i].append(elem_shares[i])
    return shares

def reconstruct_vector(share_vectors: List[List[int]], p: int = DEFAULT_P) -> List[int]:
    """Reconstructs vector from n share-vectors."""
    n = len(share_vectors)
    length = len(share_vectors[0])
    result = []
    for j in range(length):
        col_sum = sum(share_vectors[i][j] for i in range(n)) % p
        result.append(col_sum)
    return result

def generate_beaver_triple(n: int, p: int = DEFAULT_P) -> Dict[str, Any]:
    """
    Generates a Beaver Triple (u, v, w) where w = u * v mod p,
    split into n additive secret shares.
    """
    u = random.randint(0, p - 1)
    v = random.randint(0, p - 1)
    w = (u * v) % p
    return {
        "u_plain": u,
        "v_plain": v,
        "w_plain": w,
        "u_shares": share_scalar(u, n, p),
        "v_shares": share_scalar(v, n, p),
        "w_shares": share_scalar(w, n, p)
    }

def beaver_multiply_scalar(
    a_shares: List[int],
    b_shares: List[int],
    triple: Dict[str, Any],
    p: int = DEFAULT_P
) -> Dict[str, Any]:
    """
    Simulates Donald Beaver's interactive multiplication protocol across n parties.
    Returns step-by-step audit data for educational/layman demonstration.
    """
    n = len(a_shares)
    u_shares = triple["u_shares"]
    v_shares = triple["v_shares"]
    w_shares = triple["w_shares"]

    # Step 1: Local masked values d_i = a_i - u_i, e_i = b_i - v_i
    d_shares = [(a_shares[i] - u_shares[i]) % p for i in range(n)]
    e_shares = [(b_shares[i] - v_shares[i]) % p for i in range(n)]

    # Step 2: Open d and e over network (zero info leaked because u, v are one-time pads)
    d = sum(d_shares) % p
    e = sum(e_shares) % p

    # Step 3: Local share calculation
    # z_i = w_i + e * u_i + d * v_i  (+ d * e for party 0)
    z_shares = []
    for i in range(n):
        zi = (w_shares[i] + e * u_shares[i] + d * v_shares[i]) % p
        if i == 0:
            zi = (zi + d * e) % p
        z_shares.append(zi)

    reconstructed_product = sum(z_shares) % p

    return {
        "d_shares": d_shares,
        "e_shares": e_shares,
        "opened_d": d,
        "opened_e": e,
        "z_shares": z_shares,
        "reconstructed_product": reconstructed_product
    }

def private_inner_product(
    va_shares: List[List[int]],
    vb_shares: List[List[int]],
    p: int = DEFAULT_P
) -> Dict[str, Any]:
    """
    Computes private dot product <va, vb> across n parties.
    """
    n = len(va_shares)
    length = len(va_shares[0])

    steps = []
    party_accumulators = [0] * n

    for k in range(length):
        a_k_shares = [va_shares[i][k] for i in range(n)]
        b_k_shares = [vb_shares[i][k] for i in range(n)]

        triple = generate_beaver_triple(n, p)
        mult_res = beaver_multiply_scalar(a_k_shares, b_k_shares, triple, p)

        for i in range(n):
            party_accumulators[i] = (party_accumulators[i] + mult_res["z_shares"][i]) % p

        steps.append({
            "coordinate": k,
            "triple": triple,
            "mult_res": mult_res
        })

    final_result = sum(party_accumulators) % p
    return {
        "steps": steps,
        "party_accumulators": party_accumulators,
        "final_result": final_result
    }

def solve_linear_system(A: List[List[int]], b: List[int], p: int = DEFAULT_P) -> List[int]:
    """
    Solves Ax = b over finite field GF(p) using Gauss-Jordan elimination.
    """
    n = len(A)
    # Build augmented matrix
    aug = [A[r][:] + [b[r]] for r in range(n)]

    r = 0
    for c in range(n):
        if r >= n:
            break
        # Find pivot
        pivot_row = None
        for i in range(r, n):
            if aug[i][c] % p != 0:
                pivot_row = i
                break
        if pivot_row is None:
            continue

        aug[r], aug[pivot_row] = aug[pivot_row], aug[r]

        # Normalize pivot row
        lead_inv = mod_inv(aug[r][c], p)
        aug[r] = [(val * lead_inv) % p for val in aug[r]]

        # Eliminate other rows
        for i in range(n):
            if i != r and aug[i][c] % p != 0:
                factor = aug[i][c] % p
                aug[i] = [(aug[i][j] - factor * aug[r][j]) % p for j in range(n + 1)]
        r += 1

    # Extract solution
    x = [aug[i][n] % p for i in range(n)]
    return x
