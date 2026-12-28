
## 2r-l41k (claude), 2026-12-28 05:32:44Z

# 0x14032ACD0

Debug pair C9A170 (SUnit.cpp, a player goes through a warp tile). 252 of 253 instructions stand where they should with this source. What is left is the
dropped second argument (rdx) of 0x14030E370: our `xor edx, edx` moves `mov rcx, client` behind the unit type's setup. 0x14030E370 takes five more arguments on
the stack, so tools/regargs.py refuses it; the same case as 2r-l31k's and 2r-l39k's lines in docs/handoff/verifier-requests.md. It isn't in the table yet:
0x14030E370's matched body never reads rdx.
What helped: noalias on the two callees that get addresses of locals (their fields stay in registers), the unsigned type test in the assert (keeps the size
getter's own test), the two levels in one array (their loads stand before the test of the target level), unit id and type read after the life percentage.
