// An atexit destructor: stands for the compiler's ??__F symbol of the global object at 0x0000000142060CC0; its inlined
// destructor tears down the member at +0x28 and then the member at +0.
void sub_0000000140069240(void* pObject);   // 0x0000000140069240
void sub_00000001406657F0(void* pObject);   // 0x00000001406657F0
extern char g_0000000142060CE8[];   // 0x0000000142060CE8
extern char g_0000000142060CC0[];   // 0x0000000142060CC0

// 0x00000001415B7AB0
void sub_00000001415B7AB0()
{
    sub_0000000140069240(g_0000000142060CE8);
    sub_00000001406657F0(g_0000000142060CC0);
}
