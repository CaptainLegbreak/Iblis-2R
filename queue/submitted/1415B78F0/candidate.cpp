// Atexit destructor: tears down two adjacent globals, written as a plain function.
void sub_0000000140069240(void* pObject);   // 0x0000000140069240
void sub_00000001406657F0(void* pObject);   // 0x00000001406657F0
extern char g_0000000142060E48[];   // 0x0000000142060E48
extern char g_0000000142060E20[];   // 0x0000000142060E20

// 0x00000001415B78F0
void sub_00000001415B78F0()
{
    sub_0000000140069240(g_0000000142060E48);
    sub_00000001406657F0(g_0000000142060E20);
}
