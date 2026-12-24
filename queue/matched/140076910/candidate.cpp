extern "C" int atexit(void (*pFunction)());
void sub_000000014151F230();   // 0x000000014151F230

struct Holder_0000000140076910
{
    unsigned long long n00;                     // 0x00
    void* p08;                                  // 0x08
    void* p10;                                  // 0x10
};
extern Holder_0000000140076910 g_0000000141E82980;   // 0x0000000141E82980

// Clears the holder on first use and registers its teardown.
struct Init_140076910
{
    Init_140076910()
    {
        unsigned long long* p = (unsigned long long*)&g_0000000141E82980;
        for (int i = 0; i < 3; ++i) p[i] = 0;
        atexit(sub_000000014151F230);
    }
};

// Returns the process-wide holder, set up on first use.
// 0x0000000140076910
Holder_0000000140076910* sub_0000000140076910()
{
    static Init_140076910 s_tInit;
    return &g_0000000141E82980;
}
