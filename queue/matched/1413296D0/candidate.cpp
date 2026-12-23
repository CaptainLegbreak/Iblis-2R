extern "C" int atexit(void (*pFunction)());
void sub_00000001415DAD70();   // 0x00000001415DAD70

struct Holder_00000001413296D0
{
    unsigned long long n00;                     // 0x00
    void* p08;                                  // 0x08
    void* p10;                                  // 0x10
};
extern void* g_0000000142622050;   // 0x0000000142622050
// iblis: differs the holder itself, returned by address; the other unit only frees through its first field

// Clears the holder on first use and registers its teardown.
struct Init_1413296D0
{
    Init_1413296D0()
    {
        unsigned long long* p = (unsigned long long*)&g_0000000142622050;
        for (int i = 0; i < 3; ++i) p[i] = 0;
        atexit(sub_00000001415DAD70);
    }
};

// Returns the process-wide holder, set up on first use.
// 0x00000001413296D0
Holder_00000001413296D0* sub_00000001413296D0()
{
    static Init_1413296D0 s_tInit;
    return ((Holder_00000001413296D0*)&g_0000000142622050);
}
