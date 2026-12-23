// An atexit destructor the compiler made for two globals (no source line of its own), written as a plain function.
struct Map_140069240;
void sub_0000000140069240(Map_140069240* pMap);   // 0x0000000140069240
struct Object_1406657F0
{
    void sub_00000001406657F0();   // 0x00000001406657F0
};
extern char g_0000000142061A88[];   // 0x0000000142061A88
extern char g_0000000142061A60[];   // 0x0000000142061A60

// 0x00000001415B7A50
void sub_00000001415B7A50()
{
    sub_0000000140069240((Map_140069240*)g_0000000142061A88);
    ((Object_1406657F0*)g_0000000142061A60)->sub_00000001406657F0();
}
