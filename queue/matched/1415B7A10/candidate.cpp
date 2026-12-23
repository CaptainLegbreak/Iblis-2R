// An atexit destructor the compiler made for two globals (no source line of its own), written as a plain function.
struct Map_140069240;
void sub_0000000140069240(Map_140069240* pMap);   // 0x0000000140069240
struct Object_1406657F0
{
    void sub_00000001406657F0();   // 0x00000001406657F0
};
extern char g_0000000142062368[];   // 0x0000000142062368
extern char g_0000000142062340[];   // 0x0000000142062340

// 0x00000001415B7A10
void sub_00000001415B7A10()
{
    sub_0000000140069240((Map_140069240*)g_0000000142062368);
    ((Object_1406657F0*)g_0000000142062340)->sub_00000001406657F0();
}
