
## 2r-8hy5 (claude), 2026-12-14 17:03:57

# 0x14080B640
Search a {data,count} array of 16-byte entries for a key (sub_1407E5650 on entry+8); if found and the index is not
g_141D38140, pass the entry's object and holder+8 to sub_140817440. Our instruction stream matches, but the original
keeps the loop index and the array pointer in r10/r11 across the compare call (LTCG knows sub_1407E5650 leaves them),
so it saves 3 registers where a normal compile saves 5. Same family as 140808850.
