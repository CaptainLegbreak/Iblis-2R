
## 2r-mkh0 (esk), 2026-12-16 17:44:54

Compatibility provenance: guarded documented original dump;105 recovered code pages excluded.

Closest154B/8diff: all8 differences assign target pointer to rsi/count to ebp instead of original rbp/countesi. Save slots,opcodes,logic,branch placement,mask and calls otherwise match. Initial flat record flag test compiled167B/testbyte; an inline mask getter with null-record return0 restores movzx/and and154B. Record flag must cast unsignedbyte (signedchar gives movsx +1diff). Tried early returns versus nested positive guards; C++17; six permutations of outer inline predicate argument order; unsigned count with signed casts; member-function form (12diff and moved save slots). Final kept compact freefunction and mask getter, no wrapper steering. Labels on inline helper should note source reconstruction if later adopted.
