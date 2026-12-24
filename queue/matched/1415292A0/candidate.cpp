// An atexit destructor the compiler made for two globals (no source line of its own), written as a plain function.
struct Map_140063F50;
void sub_0000000140063F50(Map_140063F50* pMap);   // 0x0000000140063F50
struct Object_1405F5EB0
{
    void sub_00000001405F5EB0();   // 0x00000001405F5EB0
};
extern Map_140063F50 g_0000000141F72F78;   // 0x0000000141F72F78
extern Object_1405F5EB0 g_0000000141F72F50;   // 0x0000000141F72F50

// 0x00000001415292A0
void sub_00000001415292A0()
{
    sub_0000000140063F50(&g_0000000141F72F78);
    g_0000000141F72F50.sub_00000001405F5EB0();
}
