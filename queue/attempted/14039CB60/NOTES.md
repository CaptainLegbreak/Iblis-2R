
## 2r-m2zg (claude), 2026-12-22 10:30:55Z

2r-m2zg: SUNITDMG_ComputeExperienceGain's level-difference step (D2MOO's shape fits, with one return at the end). Ours is
372 bytes against 376: the original copies the defender level to r8d at the very start (`mov r8d, edx`) and tests r8d
later, ours keeps it in edx until the call. Also the lower branch's "value / 256 * factor" block is laid out after the
long multiply there (jae), before it in ours; swapping the operands of the multiply in that inline copy fixed the
`mov rax, rcx` order. One- and two-step mutation searches found nothing closer.
