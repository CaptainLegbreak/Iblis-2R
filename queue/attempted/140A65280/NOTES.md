
## 2r-cl07 (claude), 2026-12-22 07:14:32Z

# 0x140A65280 notes (2r-cl07, Dec 22)

Not compiler output past the cookie setup: after `mov rbx, rcx` it runs into the protected region (stc / jb pairs, junk arithmetic, jumps into the middle of instructions) that surrounds 0x140A64000, which the brief lists as protected and not a target. Release as protected code.
