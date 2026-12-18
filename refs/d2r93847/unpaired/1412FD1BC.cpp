// 0x00000001412FD1BC  CRT-style wrapper: forwards to the worker 0x1412FC63C with the first argument moved to fifth place and 1
// D2R-only (runtime/library code).

int sub_00000001412FC63C(void* p2, int n3, int n4, int n5, void* p1, int nFlag);   // 0x00000001412FC63C

// 0x00000001412FD1BC
int sub_00000001412FD1BC(void* p1, void* p2, int n3, int n4, int n5)
{
    return sub_00000001412FC63C(p2, n3, n4, n5, p1, 1);
}
