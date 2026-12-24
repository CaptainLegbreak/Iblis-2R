
## 2r-mkh0 (esk), 2026-12-19 01:34:50

# Source identity and bounded attempt

PATH_ComputeOffsetPath complete primary PathMisc.cpp308. Independently matched BackupTurn2A88C0 calls this exact routine with direction offsets -4/-2/+2; whole current loop matches target/source. No protected metadata closure (13 nodes, retail reporters opaque).

Two source-preserving probes: literal three-int directions array457B vs native463B; named scalar Triplet representation457B identical. Both exhibit false GS cookie, different stack homes and GPR phases. Native preserves start/target/offset in incoming homes and has no cookie. Do not treat six-byte length delta as six differing bytes. Both target direct calls are known ordinary source roles: direction index2D5300 exact matched, FindFreeDirection2A71F0 remains opaque four-input modern ABI (Info*, packedPoint, directions*, selectedDirection*). GetDirections full PathUtil239 table expansion was included; direction triplets14156FA70 and offsets14156F7B0 are actual target references.

Likely next useful mechanism is complete actual FindFreeDirection body under private linkage to recover LTCG escape/clobber facts, not triplet reshuffling or disabling GS. No mitigation/check/flag changes made. Literal source retained literal-array457.cpp; candidate named Triplet probe is equivalent. No exact submission.
