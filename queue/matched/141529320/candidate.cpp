// An atexit destructor: stands for the compiler's ??__F symbol of the global object at 0x0000000141F72F00; its inlined
// destructor tears down the member at +0x28 and then the member at +0.
struct Map_140063F50;
void sub_0000000140063F50(Map_140063F50* pMap);   // 0x0000000140063F50
struct Object_1405F5EB0
{
    void sub_00000001405F5EB0();   // 0x00000001405F5EB0
};
extern Map_140063F50 g_0000000141F72F28;   // 0x0000000141F72F28
extern Object_1405F5EB0 g_0000000141F72F00;   // 0x0000000141F72F00

// 0x0000000141529320
void sub_0000000141529320()
{
    sub_0000000140063F50(&g_0000000141F72F28);
    g_0000000141F72F00.sub_00000001405F5EB0();
}
