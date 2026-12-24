// An atexit destructor the compiler made for two globals (no source line of its own), written as a plain function.
struct Map_140063F50;
void sub_0000000140063F50(Map_140063F50* pMap);   // 0x0000000140063F50
struct Object_1405F5EB0
{
    void sub_00000001405F5EB0();   // 0x00000001405F5EB0
};
extern Map_140063F50 g_0000000141F71678;   // 0x0000000141F71678
extern Object_1405F5EB0 g_0000000141F71650;   // 0x0000000141F71650

// 0x0000000141529260
void sub_0000000141529260()
{
    sub_0000000140063F50(&g_0000000141F71678);
    g_0000000141F71650.sub_00000001405F5EB0();
}
