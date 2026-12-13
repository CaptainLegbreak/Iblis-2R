// An atexit destructor (the compiler's ??__F symbol): the global object's inlined destructor tears down two members.
void sub_0000000140069240(void* pObject);   // 0x0000000140069240
void sub_00000001406657F0(void* pObject);   // 0x00000001406657F0
extern char g_00000001420606D8[];   // 0x00000001420606D8
extern char g_00000001420606B0[];   // 0x00000001420606B0

// 0x00000001415B7EF0
void sub_00000001415B7EF0()
{
    sub_0000000140069240(g_00000001420606D8);
    sub_00000001406657F0(g_00000001420606B0);
}
