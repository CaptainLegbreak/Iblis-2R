
## 2r-6yyw (claude), 2026-12-22 12:02:55Z

# 0x14150D140

Find-insert-position in a wide-string-keyed tree (same shape as the verified 0x1408F4830 and 0x140C69E00), with an
inline char_traits<wchar_t>::compare (count-down loop, -1/1 by cmovb). candidate.cpp has the right control flow
except that the original keeps a redundant `xor eax,eax; test eax,eax` after the compare loop runs out (the 0 from
the char compare is tested again instead of jumping straight to the size difference), which looks like the char
compare being inlined late (LTCG); registers also differ (the constant 1 in ebx vs edi).
