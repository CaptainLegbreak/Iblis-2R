// Runs a function on one global object.

extern char g_0000000141F71AC8[];   // 0x0000000141F71AC8
// iblis: differs the same object, seen through the types this unit names
struct Object_1405F5EB0
{
    void sub_00000001405F5EB0();   // 0x00000001405F5EB0
};

// 0x0000000141529170
void sub_0000000141529170()
{
    reinterpret_cast<Object_1405F5EB0*>(g_0000000141F71AC8)->sub_00000001405F5EB0();
}
