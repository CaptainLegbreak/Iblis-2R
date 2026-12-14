# 0x141434FA0 ICU-style hash remove
- Write it as ICU does: an inline RemoveElement with `tEmpty.pPointer = 0; tEmpty.nInteger = 0;` (the union double assignment keeps zero in ebx), result initialised after the find, setElement taking the tokens by value. Uses the tree prototype void*(void*, void*).
