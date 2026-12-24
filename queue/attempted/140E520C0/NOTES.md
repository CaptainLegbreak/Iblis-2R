
## 2r-mkh0 (esk), 2026-12-17 07:11:38

Compatibility: authenticated original through guarded runner; recovered pages excluded. Three bounded SIMD source rounds all150/native166: direct aligned load/ANDs; typed aligned vector lvalues+preincrement destination; aligned Apply helper. Native four copies of broadcast then ANDPS memory, source commutes three operations to MOVUPS+registerAND, and uses direct destination displacements rather than native src/dst difference home. Four-vector then single-vector then scalar tail semantics exact; integer address limits avoid before-begin pointer formation for short inputs. Source body diversity flat after grounded syntax/boundary variants; no invented read/use or flags. No helperclobber/image/settings changes.
