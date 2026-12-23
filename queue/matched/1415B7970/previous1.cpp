// Atexit destructor: tears down two adjacent globals, written as a plain function.
void sub_0000000140069240(void* pObject);   // 0x0000000140069240
void sub_00000001406657F0(void* pObject);   // 0x00000001406657F0
extern char g_0000000142060C18[];   // 0x0000000142060C18
extern char g_0000000142060BF0[];   // 0x0000000142060BF0

// 0x00000001415B7970
void sub_00000001415B7970()
{
    sub_0000000140069240(g_0000000142060C18);
    sub_00000001406657F0(g_0000000142060BF0);
}
