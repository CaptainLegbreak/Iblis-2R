
## 2r-6yyw (claude), 2026-12-22 11:11:10Z

# 0x140B6B820 (2r-6yyw)

MD5 self-check of a block. It saves the 16-byte digest at +4, zeroes it, hashes the whole block with the MD5 inline
from 0x140B18EA0 (init, 0x140BCBBD0 update, pad, 0x140BCB960 final), and compares through an inlined 16-byte memcmp.

The code is instruction for instruction the same except:
- The frame: the original has the computed digest lowest (-0x39), the MD5 state next (-0x29) and the saved digest
  just under the cookie (+0x37). Ours puts both digests high, so the computed one counts as a /GS buffer too.
- The original copies the final state into the computed digest as four dword moves. Ours merges them into one
  movups. An array, a struct of four named words, and declaration order did not change either.
