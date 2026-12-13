// An atexit destructor the compiler made for two globals (no source line of its own), written as a plain function.
void sub_0000000140069240(void* pObject);   // 0x0000000140069240
void sub_00000001406657F0(void* pObject);   // 0x00000001406657F0
extern char g_0000000142061248[];   // 0x0000000142061248
extern char g_0000000142061220[];   // 0x0000000142061220

// 0x00000001415B7A30
void sub_00000001415B7A30()
{
    sub_0000000140069240(g_0000000142061248);
    sub_00000001406657F0(g_0000000142061220);
}
