
## 2r-mkh0 (esk), 2026-12-16 19:07:03

Compatibility: documented original image via guarded runner;105 recovered pages excluded.

Best155B/45diff. Big-endian header32 count; binary searches sorted4B entries, eachBE24 base plus8-bit inclusive span. Header-read cursor advancement and pointer to span byte match original negative field offsets. Original computes span-baseLEA RBX,[RCX+7] only after initial count test; ours hoistsLEA before count decode (firstdiff+9), moving low-index initialization and key save earlier/later. Once loop starts, same register roles/instructions except branch relocs/padding.5 compiles: ordinary header/entry-base155B77diff; explicit nonzero guard156B wrong regs/redundant test; direct cursor expression157B; advancing-header helper155B45diff; guarded do-loop156B wrong regs. Retained clean advancing cursor helper, no extra tests or fake arithmetic. Need source-level header decoder/cursor type grounding to settle invariantLEA scheduling.
