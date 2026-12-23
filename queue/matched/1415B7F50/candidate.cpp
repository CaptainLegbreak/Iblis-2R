// An atexit destructor (the compiler's ??__F symbol): the global object's inlined destructor tears down two members.
struct Map_140069240;
void sub_0000000140069240(Map_140069240* pMap);   // 0x0000000140069240
struct Object_1406657F0
{
    void sub_00000001406657F0();   // 0x00000001406657F0
};
extern char g_00000001420614B8[];   // 0x00000001420614B8
extern char g_0000000142061490[];   // 0x0000000142061490

// 0x00000001415B7F50
void sub_00000001415B7F50()
{
    sub_0000000140069240((Map_140069240*)g_00000001420614B8);
    ((Object_1406657F0*)g_0000000142061490)->sub_00000001406657F0();
}
