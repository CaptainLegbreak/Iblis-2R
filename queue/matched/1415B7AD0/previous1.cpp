// An atexit destructor: stands for the compiler's ??__F symbol of the global object at 0x0000000142060970; its inlined
// destructor tears down the member at +0x28 and then the member at +0.
void sub_0000000140069240(void* pObject);   // 0x0000000140069240
void sub_00000001406657F0(void* pObject);   // 0x00000001406657F0
extern char g_0000000142060998[];   // 0x0000000142060998
extern char g_0000000142060970[];   // 0x0000000142060970

// 0x00000001415B7AD0
void sub_00000001415B7AD0()
{
    sub_0000000140069240(g_0000000142060998);
    sub_00000001406657F0(g_0000000142060970);
}
