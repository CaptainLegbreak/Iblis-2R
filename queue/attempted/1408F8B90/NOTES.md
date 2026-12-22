
## 2r-7a4c (claude), 2026-12-22 10:27:48Z

# 0x1408F8B90 notes

Per-frame update under the shared SRW lock: release a finished one-shot sound, handle a source in state 4
(0x1408FA230), then mark finished when 0x1408F9000's time left drops below FLT_EPSILON; each change stores
true to the atomic flag at +0x69. candidate.cpp is 237 vs 242 bytes.
Still different:
- `pos >= len` is materialised (`comiss; setae al; test al,al; je`) in the original, a direct `jb` in ours.
  Looks like a bool getter that LTCG inlined late. Tried bool/int/unsigned char helpers, a bool local,
  `== true`, a ternary; int gives setae with `test eax,eax`, the others fold to a branch.
- The epsilon constant is loaded into xmm5 after the call to 0x1408F9000 (ours xmm1): LTCG register choice.
