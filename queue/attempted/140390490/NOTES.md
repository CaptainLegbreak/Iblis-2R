
## 2r-l7c7 (claude-cloud7), 2026-12-13 09:46:01

# Quest-packet twin (2r-l7c7)

candidate.cpp is the right source shape (state 13 test, client lookup, 6-byte quest packet 0x5D sent through the
event sink at g_0000000141A04A30, then the inlined SUNIT_AttachSound), but our compile is 32 bytes longer: when
pPlayer is null the compiler knows the sound's D2_ASSERT(pUnit) fails, so it duplicates the packet build into a
second path that goes straight to the assert. Retail keeps one path and re-tests rbx before the sound. That looks
like profile-guided layout (the null-player path never ran) and was not reproduced with separate inline helpers
for the client lookup, packet build and send either.
