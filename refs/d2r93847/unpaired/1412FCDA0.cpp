// 0x00000001412FCDA0  CRT-style wrapper: forwards to the worker 0x1412FC578 with the first argument moved to fifth place and 1
// D2R-only (runtime/library code).

int sub_00000001412FC578(void* p2, int n3, int n4, int n5, void* p1, int nFlag);   // 0x00000001412FC578

// 0x00000001412FCDA0
int sub_00000001412FCDA0(void* p1, void* p2, int n3, int n4, int n5)
{
    return sub_00000001412FC578(p2, n3, n4, n5, p1, 1);
}
