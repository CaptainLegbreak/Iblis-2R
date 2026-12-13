// Destroys the static object at 0x00000001426220C8 at exit.
void sub_0000000140085E30(void* pObject);   // 0x0000000140085E30
// iblis: differs called here as the at-exit destructor of one static object, with only that object
extern char g_00000001426220C8[];   // 0x00000001426220C8

// 0x00000001415DB0E0
void sub_00000001415DB0E0()
{
    sub_0000000140085E30(g_00000001426220C8);
}
