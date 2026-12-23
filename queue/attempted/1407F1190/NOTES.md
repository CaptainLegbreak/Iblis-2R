Identical code except virtual call slot: 1407F1190 calls [rax+0x70], 1407F1330 calls [rax+0x80]; same callees 1407E3030/1407E5090 and all other instructions normalized-equal.

## 2r-n5kt (claude), 2026-12-23 00:44:22Z

one register: the first release after the call loads the vtable into r8 in the image, into rax here (xadd uses edx in both). Tried: temporaries and named names, nested helpers, int/uchar results, four release forms, fetch_sub, walk.py for a minute; everything else equal. Same base as 0x1407F0DA0
