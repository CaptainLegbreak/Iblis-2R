// An atexit destructor the compiler made for two globals (no source line of its own), written as a plain function.
struct Map_140069240;
void sub_0000000140069240(Map_140069240* pMap);   // 0x0000000140069240
struct Object_1406657F0
{
    void sub_00000001406657F0();   // 0x00000001406657F0
};
extern char g_0000000142061608[];   // 0x0000000142061608
extern char g_00000001420615E0[];   // 0x00000001420615E0

// 0x00000001415B7A70
void sub_00000001415B7A70()
{
    sub_0000000140069240((Map_140069240*)g_0000000142061608);
    ((Object_1406657F0*)g_00000001420615E0)->sub_00000001406657F0();
}
