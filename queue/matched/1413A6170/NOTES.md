# 0x1413A6170 ICU-style hash remove
- Write it as ICU does: an inline RemoveElement with `tEmpty.pPointer = 0; tEmpty.nInteger = 0;` (the union double assignment keeps zero in ebx), result initialised after the find, setElement taking the tokens by value. Uses the tree prototype void*(void*, void*).
