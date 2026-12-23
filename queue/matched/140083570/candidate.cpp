extern "C" int atexit(void (*pFunction)());
void sub_00000001415AD920();   // 0x00000001415AD920

struct Holder_0000000140083570
{
    unsigned long long n00;                     // 0x00
    void* p08;                                  // 0x08
    void* p10;                                  // 0x10
};
extern void* g_0000000141F71C10;   // 0x0000000141F71C10
// iblis: differs the holder itself, returned by address; the other unit only frees through its first field

// Clears the holder on first use and registers its teardown.
struct Init_140083570
{
    Init_140083570()
    {
        unsigned long long* p = (unsigned long long*)&g_0000000141F71C10;
        for (int i = 0; i < 3; ++i) p[i] = 0;
        atexit(sub_00000001415AD920);
    }
};

// Returns the process-wide holder, set up on first use.
// 0x0000000140083570
Holder_0000000140083570* sub_0000000140083570()
{
    static Init_140083570 s_tInit;
    return ((Holder_0000000140083570*)&g_0000000141F71C10);
}
