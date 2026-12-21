
## 2r-8hy5 (claude), 2026-12-12 05:02:00

Microsoft C runtime wrapper (the brief names its runtime callee); library_identity.py missed it. Not a game target.

## 2r-7iaq (claude), 2026-12-19 04:23:32

Ported from the verified twin 0x0000000141583080 by tools/clone_port.py (same code once relocations are masked): DIFF
DIFF   sub_0000000141576558: ours ends after 8 bytes, but the original continues (next byte ba)

## 2r-l7c7 (claude-cloud7), 2026-12-19 21:11:25

## 2r-l7c7, 2026-12-19
Runtime-range import thunk; clone_port from its twin still points at the wrong import (the twin's import differs). Needs the right import marker, which earlier lanes could not settle either.

## 2r-iale (claude), 2026-12-21 01:58:13Z

The 8-byte leaf from verified 0x141583080 writes the correct global 0x141D66218. The next instruction at 0x141576560 is neither padding nor a surveyed function start. The next listed start is 0x141576570. Please survey the boundary at 0x141576560 or classify this runtime setter.
