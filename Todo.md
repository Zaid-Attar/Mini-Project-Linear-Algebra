# Worklet 1 — My Tasks (Vector Implementation)

**Project:** Mini Project 16 — Linear Algebra Library for Secure Computation
**My piece:** Vector class (`vector.py`)
**Next review:** W6 · Sep 19 · 10% weight (50% of that grade is Foundations-First)

---

## Worklet 1 overview (full scope, for context)

- [ ] Implement modular arithmetic over a prime field (add, sub, mul, inverse) — *Trushant, `field.py`*
- [ ] Design Vector and Matrix classes parameterised by the field — *me (Vector) + Swayam (Matrix)*
- [ ] Implement addition, scalar multiplication, transpose, and equality
- [ ] Implement matrix multiplication and analyse its complexity — *Swayam*
- [ ] Test field laws (associativity, inverses) and matrix identities

## My tasks — Vector (`vector.py`)

- [ ] Confirm `FieldElement` exposes `.value` and `.p` publicly (blocked on Trushant's stub)
- [ ] `__init__` — build from list of `FieldElement`, enforce all elements share the same `p`
- [ ] `__len__`
- [ ] `__eq__` — compare length, field `p`, and element values
- [ ] `add(other)` — element-wise add, returns new Vector (immutable — no in-place mutation)
- [ ] `scale(scalar)` — scalar multiplication, returns new Vector
- [ ] `dot(other)` — sum of products over the field, returns `FieldElement`
  - [ ] Raise `ValueError` on length mismatch
  - [ ] Raise `ValueError` on field (prime) mismatch
- [ ] `_check_compatible(other)` helper for the two checks above

## Tests to write (`tests/test_vector.py`)

- [ ] Dot product matches hand-computed example (e.g. `[3,7,2]·[4,1,5] = 29 mod p`)
- [ ] Add is commutative: `a.add(b) == b.add(a)`
- [ ] `dot()` raises on mismatched vector length
- [ ] `dot()` raises on mismatched field/prime
- [ ] Original vectors unchanged after `add`/`scale`/`dot` (confirms immutability)

## Git / process

- [ ] Push base folder structure (`field.py`, `vector.py`, `matrix.py`, `tests/`, `README.md`, `.gitignore`)
- [ ] Small, frequent commits — not one big dump before the review
- [ ] Sync with Swayam — Matrix multiply and Vector dot share the same "sum over field" logic

## Viva prep (W6)

- [ ] Why does `dot()` need a field-mismatch check, not just a length check?
- [ ] Why do `add`/`scale`/`dot` return new Vectors instead of mutating `self`? (protects distributed share state)
- [ ] What's the time complexity of `dot()`? → O(n)
- [ ] Trace through the hand-computed dot product example and verify it mod p