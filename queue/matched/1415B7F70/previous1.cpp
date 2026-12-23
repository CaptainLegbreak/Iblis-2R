// An atexit destructor (the compiler's ??__F symbol): the global object's inlined destructor tears down two members.
void sub_0000000140069240(void* pObject);   // 0x0000000140069240
void sub_00000001406657F0(void* pObject);   // 0x00000001406657F0
extern char g_0000000142062608[];   // 0x0000000142062608
extern char g_00000001420625E0[];   // 0x00000001420625E0

// 0x00000001415B7F70
void sub_00000001415B7F70()
{
    sub_0000000140069240(g_0000000142062608);
    sub_00000001406657F0(g_00000001420625E0);
}
