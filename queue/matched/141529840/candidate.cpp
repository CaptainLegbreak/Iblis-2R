// An atexit destructor (the compiler's ??__F symbol): the global object's inlined destructor tears down two members.
struct Map_140063F50;
void sub_0000000140063F50(Map_140063F50* pMap);   // 0x0000000140063F50
struct Object_1405F5EB0
{
    void sub_00000001405F5EB0();   // 0x00000001405F5EB0
};
extern Map_140063F50 g_0000000141F71628;   // 0x0000000141F71628
extern Object_1405F5EB0 g_0000000141F71600;   // 0x0000000141F71600

// 0x0000000141529840
void sub_0000000141529840()
{
    sub_0000000140063F50(&g_0000000141F71628);
    g_0000000141F71600.sub_00000001405F5EB0();
}
