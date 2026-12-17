
## 2r-mkh0 (esk), 2026-12-16 17:49:31

Compatibility provenance: guarded documented original dump;105 recovered code pages excluded.

Blocked by original external conditional tail branch to1404EE360. Our natural void tail call compiles JNEret + JMPcallee (7B) versus original JEcallee (6B); comparator reaches relocated field at+96 and reads unrelated original bytes, reporting wrong-address use rather than scalar distance. Do not interpret printed target address as evidence of wrong callee marker. Correct callee is proved by original branch target. Body is155B vs154B; additionally key/map are r9/r8 rather than original r8/r9. Pointer-walk rewrite with explicit found-node local fixes original loopinstruction order and operand direction. Hash is standard fmix64, bucket pointer chain lookup; checks type1,state2,owner null then restarts base8 bytes below.

Tried direct pointer-to-pointer loop; explicit node local walk (strongest source); member method; inlined Lookup helper returning node; C++17. External conditional tail unchanged. No compiler-visible source body for restart callee (open) used. Canonical source retained work/1404F00B0/candidate.cpp and pointerwalk.cpp because distance metric can be null on relocation alignment problems.
