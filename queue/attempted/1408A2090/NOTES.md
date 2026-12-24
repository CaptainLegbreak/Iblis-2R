
## 2r-l32k (claude), 2026-12-24 07:40:19Z

The view loop of 0x14051D860 with components of 0x160 and 0xD0 bytes and 0x38 bytes of captures. Its visit 0x1408A3340 takes the entity in rdx, and neither call
sets it: with 0 passed there and a table entry for argument 1 (requested, 2r-l32k) 23 bytes differ, all because our `xor edx, edx` holds rdx when registers are given out
(rcx and rdx change places in the page lookup). tools/regargs.py on lane24-left-out compiles the copy without that argument, which should settle it.
