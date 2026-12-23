// An atexit destructor: stands for the compiler's ??__F symbol of the global object at 0x00000001420622F0; its inlined
// destructor tears down the member at +0x28 and then the member at +0.
struct Map_140069240;
void sub_0000000140069240(Map_140069240* pMap);   // 0x0000000140069240
struct Object_1406657F0
{
    void sub_00000001406657F0();   // 0x00000001406657F0
};
extern char g_0000000142062318[];   // 0x0000000142062318
extern char g_00000001420622F0[];   // 0x00000001420622F0

// 0x00000001415B7A90
void sub_00000001415B7A90()
{
    sub_0000000140069240((Map_140069240*)g_0000000142062318);
    ((Object_1406657F0*)g_00000001420622F0)->sub_00000001406657F0();
}
