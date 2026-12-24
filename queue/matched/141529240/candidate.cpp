// An atexit destructor the compiler made for two globals (no source line of its own), written as a plain function.
struct Map_140063F50;
void sub_0000000140063F50(Map_140063F50* pMap);   // 0x0000000140063F50
struct Object_1405F5EB0
{
    void sub_00000001405F5EB0();   // 0x00000001405F5EB0
};
extern Map_140063F50 g_0000000141F733B8;   // 0x0000000141F733B8
extern Object_1405F5EB0 g_0000000141F73390;   // 0x0000000141F73390

// 0x0000000141529240
void sub_0000000141529240()
{
    sub_0000000140063F50(&g_0000000141F733B8);
    g_0000000141F73390.sub_00000001405F5EB0();
}
