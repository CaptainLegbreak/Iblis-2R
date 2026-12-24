struct View_140EE30B0
{
    const char* p;                          // 0x00
    unsigned int n;                         // 0x08
};
unsigned int sub_0000000140F1F0C0(const View_140EE30B0* key);   // 0x0000000140F1F0C0

struct Class_140F1ED20
{
    char unk0x00[0x30];
    void** ppProperties;                    // 0x30
};
struct Object_140F1ED20
{
    virtual void Vf0();
    virtual void Vf1();
    virtual void Vf2();
    virtual void Vf3();
    virtual void Vf4();
    virtual Class_140F1ED20* GetClass();   // slot 5

    bool SetRadius(const void* pValue);
};
unsigned char sub_00000001407854A0(Object_140F1ED20* pObject, void* pProperty, const void* pValue);   // 0x00000001407854A0

extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x00000001414DFC8C

// non-original: the guard of a function-local static, spelled out as the compiler writes it. The plain static was tried and
// isn't equal: the block behind the guard isn't laid out and coloured as in the retail build. The footer stands in a namespace
// here, because under both plain names the compiler takes that block for one that hardly ever runs and moves it to the end.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
extern int g_0000000141E82770;   // 0x0000000141E82770
extern unsigned int g_0000000141E82740;   // 0x0000000141E82740

// The index of the property "Radius", looked up once.
__forceinline unsigned int Index_140F1ED20()
{
    if (g_0000000141E82770 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141E82770);
        if (g_0000000141E82770 == -1)
        {
            View_140EE30B0 tName = { "Radius", 6 };
            g_0000000141E82740 = sub_0000000140F1F0C0(&tName);
            crt::_Init_thread_footer(&g_0000000141E82770);
        }
    }
    return g_0000000141E82740;
}

// Sets the property "Radius".
// 0x0000000140F1ED20
bool Object_140F1ED20::SetRadius(const void* pValue)
{
    const unsigned int nIndex = Index_140F1ED20();
    return sub_00000001407854A0(this, GetClass()->ppProperties[nIndex], pValue) != 0;
}
