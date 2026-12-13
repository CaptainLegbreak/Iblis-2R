
## 2r-whbo (claude), 2026-12-13 07:23:56

Protobuf message InternalSerialize: if has-bit 0, write field 1 (sub-message, or the default instance's when null) with sub_14075AB50(1, msg, target); then, when unknown fields exist (metadata at +8 with a non-null +8), tail-call sub_140A6CCA0(&metadata, target).
Logic and calls match. The residue is register allocation: the original loads the sub-message pointer into rax and keeps the target in rdx (mov r8,rdx; mov ecx,1; mov rdx,rax), ours loads straight into rdx and keeps the target in r8. Tried an if/assign local, a ternary, an inline reference accessor (both branch orders) and an unsigned field number; none moved it.
