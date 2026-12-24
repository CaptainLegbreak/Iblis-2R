#include <new>
extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(strlen)

struct Allocator_140CBB2C0 { virtual void Slot0(); virtual void* Allocate(unsigned long long, unsigned long long); };
extern char g_0000000141998D18[];   // 0x0000000141998D18
extern const char g_00000001416B0FC8[];   // 0x00000001416B0FC8

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

inline unsigned long long Length_140CBB2C0(const char* pText)
{
    return *pText ? strlen(pText) : 0;
}

struct Name_140CBB2C0 : String_1400357E0
{
    Name_140CBB2C0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    Name_140CBB2C0(const char* pText) { sub_000000014005CDB0(this, pText, Length_140CBB2C0(pText)); }
};

struct sub_00000001401597E0_Obj
{
    const void* pVtbl;
    char pad8[0x198];
};
sub_00000001401597E0_Obj* sub_00000001401597E0(sub_00000001401597E0_Obj* pThis, void* pFirst, void* pSecond);   // 0x00000001401597E0
// iblis: differs the base constructor; this caller passes its two arguments on

struct Panel_140CBB2C0 : sub_00000001401597E0_Obj
{
    Panel_140CBB2C0(void* pFirst, void* pSecond)
    {
        sub_00000001401597E0(this, pFirst, pSecond);
        pVtbl = g_00000001416B0FC8;
    }
};

// The cinematics screen: the base panel plus the names of the videos it plays.
struct Cinematics_140CBB2C0 : Panel_140CBB2C0
{
    Name_140CBB2C0 tIntro;                  // 0x1A0
    Name_140CBB2C0 tAct2;                   // 0x1C8
    Name_140CBB2C0 tAct3;                   // 0x1F0
    Name_140CBB2C0 tAct4;                   // 0x218
    Name_140CBB2C0 tAct4End;                // 0x240
    Name_140CBB2C0 tExpansionIntro;         // 0x268
    Name_140CBB2C0 tExpansionEnd;           // 0x290
    int n2B8;                               // 0x2B8
    int n2BC;                               // 0x2BC
    int n2C0;                               // 0x2C0
    int n2C4;                               // 0x2C4
    unsigned long long n2C8;                // 0x2C8
    int n2D0;                               // 0x2D0
    void* p2D8;                             // 0x2D8

    Cinematics_140CBB2C0(void* pFirst, void* pSecond)
        : Panel_140CBB2C0(pFirst, pSecond), tIntro("d2intro"), tAct2("act2/Act02start", 15), tAct3("act3/Act03start", 15), tAct4("act4/Act04start", 15),
          tAct4End("act4/Act04end", 13), tExpansionIntro("D2x_Intro", 9), tExpansionEnd("act5/D2x_Out", 12)
    {
        n2BC = 2;
        n2B8 = 0;
        p2D8 = nullptr;
        n2C0 = 3;
        n2C4 = 4;
        n2C8 = 4;
        n2D0 = 5;
    }
};

// 0x0000000140CBB2C0
Cinematics_140CBB2C0* sub_0000000140CBB2C0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = ((Allocator_140CBB2C0*)g_0000000141998D18)->Allocate(sizeof(Cinematics_140CBB2C0), 4);
    return pMemory ? new (pMemory) Cinematics_140CBB2C0(pFirst, pSecond) : nullptr;
}
