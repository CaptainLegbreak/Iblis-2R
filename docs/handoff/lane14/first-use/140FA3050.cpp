struct View_140F673E0
{
    const char* p;                          // 0x00
    unsigned int n;                         // 0x08
};
unsigned int sub_0000000140FA33F0(const View_140F673E0* key);   // 0x0000000140FA33F0

struct Class_140FA3050
{
    char unk0x00[0x30];
    void** ppProperties;                    // 0x30
};
struct Object_140FA3050
{
    virtual void Vf0();
    virtual void Vf1();
    virtual void Vf2();
    virtual void Vf3();
    virtual void Vf4();
    virtual Class_140FA3050* GetClass();   // slot 5

    bool SetRadius(const void* pValue);
};
unsigned char sub_00000001407F65C0(Object_140FA3050* pObject, void* pProperty, const void* pValue);   // 0x00000001407F65C0

extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x000000014156E2CC

// non-original: the guard of a function-local static, spelled out as the compiler writes it. The plain static was tried and
// isn't equal: the block behind the guard isn't laid out and coloured as in the retail build. The footer stands in a namespace
// here, because under both plain names the compiler takes that block for one that hardly ever runs and moves it to the end.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x000000014156E26C
}
extern int g_0000000141F719BC;   // 0x0000000141F719BC
extern unsigned int g_0000000141F71998;   // 0x0000000141F71998

// The index of the property "Radius", looked up once.
__forceinline unsigned int Index_140FA3050()
{
    if (g_0000000141F719BC > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141F719BC);
        if (g_0000000141F719BC == -1)
        {
            View_140F673E0 tName = { "Radius", 6 };
            g_0000000141F71998 = sub_0000000140FA33F0(&tName);
            crt::_Init_thread_footer(&g_0000000141F719BC);
        }
    }
    return g_0000000141F71998;
}

// Sets the property "Radius".
// 0x0000000140FA3050
bool Object_140FA3050::SetRadius(const void* pValue)
{
    const unsigned int nIndex = Index_140FA3050();
    return sub_00000001407F65C0(this, GetClass()->ppProperties[nIndex], pValue) != 0;
}
