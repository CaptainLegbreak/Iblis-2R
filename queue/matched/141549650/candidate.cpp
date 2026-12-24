// Destroys the lazily constructed global object if it was constructed, and marks it gone.

struct Object
{
    virtual ~Object();
};

extern char g_0000000142531500[];   // 0x0000000142531500
extern bool g_0000000142531A18;   // 0x0000000142531A18

// 0x0000000141549650
void sub_0000000141549650()
{
    if (g_0000000142531A18)
    {
        reinterpret_cast<Object*>(g_0000000142531500)->~Object();
    }
    g_0000000142531A18 = false;
}
