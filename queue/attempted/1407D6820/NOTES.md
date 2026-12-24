
## 2r-mkh0 (esk), 2026-12-17 11:26:31

# Matching notes
Compatibility: authenticated documented original image; recovered pages excluded by guarded runner.

Four structural probes plus initial field correction. Correct 64B element has id0, kind8, Array10 and OtherArray28. Default both arrays then assign176 B zeros both before calls (wrong). Actual member copy constructors zero+assign each sequentially170 B but source cursor biased firstArray10 versus native secondArray28; first call needsMOV vsnativeLEA, second opposite, native counter/destination update order differs. Nested Both copy boundary172 still wrong; genuine std::uninitialized_copy198 B. Restored correct flat170 source. Apparent callee mismatch is shifted call instruction, no image/reloc tool defect. Need genuine late copy/cursor boundary; no guessed helper body/clobber or extra qualifier used.
