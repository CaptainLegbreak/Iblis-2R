// An atexit destructor the compiler made for two globals (no source line of its own), written as a plain function.
void sub_0000000140069240(void* pObject);   // 0x0000000140069240
void sub_00000001406657F0(void* pObject);   // 0x00000001406657F0
extern char g_0000000142062368[];   // 0x0000000142062368
extern char g_0000000142062340[];   // 0x0000000142062340

// 0x00000001415B7A10
void sub_00000001415B7A10()
{
    sub_0000000140069240(g_0000000142062368);
    sub_00000001406657F0(g_0000000142062340);
}
