# Worklet 1 — Task Sheet

**Member:** Trushant Chilvery (MIS: 612415040) — Group Leader
**Group:** UGPCSE : 25
**Worklet:** Worklet 1 — Field Arithmetic & Core Types

## Role Summary

Trushant coordinates the overall progress of Worklet 1, making sure the
team stays on schedule and that everyone's work fits together correctly.
On the technical side, he owns the core Field Element logic — the very
first layer that every other part of the library (Vector, Matrix, and
later Worklet 2 and Worklet 3) depends on.

## Tasks

- [ ] Coordinate weekly progress across all four members of Worklet 1
      and track blockers.
- [ ] Decide on and document the prime number `p` used for the finite
      field, in agreement with the team.
- [ ] Implement the `FieldElement` class:
  - [ ] Addition
  - [ ] Subtraction
  - [ ] Multiplication
  - [ ] Modular inverse (extended Euclidean algorithm)
- [ ] Handle and document the edge case of inverting 0 (undefined —
      report as an error, not a wrong answer).
- [ ] Write unit tests for field axioms: associativity, commutativity,
      additive/multiplicative identity, and `a × inverse(a) = 1` for all
      `a ≠ 0`.
- [ ] Freeze the Field Element interface (method names, inputs, outputs)
      with the team before Zaid and Swayam build Vector/Matrix on top of it.
- [ ] Represent Worklet 1 at the week-3 design review, alongside the rest
      of the group.

## Depends On

- Agreed domain model and interface contract from the joint two-week
  design phase (Weeks 1–2).

## Feeds Into

- Zaid Attar's Vector class (built on top of `FieldElement`).
- Swayam Awate's Matrix class (built on top of `FieldElement` via Vector).
- Worklet 2 and Worklet 3, which both consume the Field Element type.