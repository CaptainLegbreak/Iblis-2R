// An atexit destructor (the compiler's ??__F symbol): the global object's inlined destructor tears down two members.
struct Map_140069240;
void sub_0000000140069240(Map_140069240* pMap);   // 0x0000000140069240
struct Object_1406657F0
{
    void sub_00000001406657F0();   // 0x00000001406657F0
};
extern char g_0000000142062158[];   // 0x0000000142062158
extern char g_0000000142062130[];   // 0x0000000142062130

// 0x00000001415B7F30
void sub_00000001415B7F30()
{
    sub_0000000140069240((Map_140069240*)g_0000000142062158);
    ((Object_1406657F0*)g_0000000142062130)->sub_00000001406657F0();
}
