extern "C" int atexit(void (*pFunction)());
void sub_000000014154C550();   // 0x000000014154C550

struct Holder_00000001412A3100
{
    unsigned long long n00;                     // 0x00
    void* p08;                                  // 0x08
    void* p10;                                  // 0x10
};
extern Holder_00000001412A3100 g_00000001425324E0;   // 0x00000001425324E0

// Clears the holder on first use and registers its teardown.
struct Init_1412A3100
{
    Init_1412A3100()
    {
        unsigned long long* p = (unsigned long long*)&g_00000001425324E0;
        for (int i = 0; i < 3; ++i) p[i] = 0;
        atexit(sub_000000014154C550);
    }
};

// Returns the process-wide holder, set up on first use.
// 0x00000001412A3100
Holder_00000001412A3100* sub_00000001412A3100()
{
    static Init_1412A3100 s_tInit;
    return &g_00000001425324E0;
}
