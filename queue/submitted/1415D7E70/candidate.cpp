// Destroys the lazily constructed global object if it was constructed, and marks it gone.

struct Object
{
    virtual ~Object();
};

extern char g_0000000142621060[];   // 0x0000000142621060
extern bool g_0000000142621578;   // 0x0000000142621578

// 0x00000001415D7E70
void sub_00000001415D7E70()
{
    if (g_0000000142621578)
    {
        reinterpret_cast<Object*>(g_0000000142621060)->~Object();
    }
    g_0000000142621578 = false;
}
