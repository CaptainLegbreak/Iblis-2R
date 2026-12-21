
## 2r-mid1 (claude), 2026-12-21 12:40:57Z

# 1403AEDB0

Best source is in candidate.cpp. With the LTCG dropped-argument setup removed (the assert message argument), it compiles to 167 bytes, same as the original.

The remaining difference is layout starting at +0x30: the original emits the type/mode branch tree with the type-1 block first, then type-0, then the common handle call. Our copy emits the type-0 block first and uses a different register for the type temp. Tried nested ifs, switch, and a bool flag; those gave 165, 168, and 165 bytes after the LTCG strip, not equal.
