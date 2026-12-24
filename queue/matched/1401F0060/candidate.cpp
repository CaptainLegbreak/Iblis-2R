extern "C" int __cdecl atexit(void (__cdecl* pfnFunction)(void));
void sub_0000000141524230();   // 0x0000000141524230

struct Holder1401F0060
{
    void* pValue;
};

extern Holder1401F0060 g_0000000141E9DDE8;   // 0x0000000141E9DDE8

struct Initializer1401F0060
{
    Initializer1401F0060()
    {
        g_0000000141E9DDE8.pValue = 0;
        atexit(sub_0000000141524230);
    }
};

// Gives the shared holder, made empty on first use.
// 0x00000001401F0060
Holder1401F0060* sub_00000001401F0060()
{
    static Initializer1401F0060 s_Init;
    return &g_0000000141E9DDE8;
}
