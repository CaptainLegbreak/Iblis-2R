#include <new>
extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(strlen)

struct Allocator_140D3E6D0 { virtual void Slot0(); virtual void* Allocate(unsigned long long, unsigned long long); };
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern const char g_000000014179E580[];   // 0x000000014179E580

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

inline unsigned long long Length_140D3E6D0(const char* pText)
{
    return *pText ? strlen(pText) : 0;
}

struct Name_140D3E6D0 : String_140035890
{
    Name_140D3E6D0(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    Name_140D3E6D0(const char* pText) { sub_000000014005CDA0(this, pText, Length_140D3E6D0(pText)); }
};

struct sub_0000000140190540_Obj
{
    const void* pVtbl;
    char pad8[0x198];
};
sub_0000000140190540_Obj* sub_0000000140190540(sub_0000000140190540_Obj* pThis, void* pFirst, void* pSecond);   // 0x0000000140190540
// iblis: differs the base constructor; this caller passes its two arguments on

struct Panel_140D3E6D0 : sub_0000000140190540_Obj
{
    Panel_140D3E6D0(void* pFirst, void* pSecond)
    {
        sub_0000000140190540(this, pFirst, pSecond);
        pVtbl = g_000000014179E580;
    }
};

// The cinematics screen: the base panel plus the names of the videos it plays.
struct Cinematics_140D3E6D0 : Panel_140D3E6D0
{
    Name_140D3E6D0 tIntro;                  // 0x1A0
    Name_140D3E6D0 tAct2;                   // 0x1C8
    Name_140D3E6D0 tAct3;                   // 0x1F0
    Name_140D3E6D0 tAct4;                   // 0x218
    Name_140D3E6D0 tAct4End;                // 0x240
    Name_140D3E6D0 tExpansionIntro;         // 0x268
    Name_140D3E6D0 tExpansionEnd;           // 0x290
    int n2B8;                               // 0x2B8
    int n2BC;                               // 0x2BC
    int n2C0;                               // 0x2C0
    int n2C4;                               // 0x2C4
    unsigned long long n2C8;                // 0x2C8
    int n2D0;                               // 0x2D0
    void* p2D8;                             // 0x2D8

    Cinematics_140D3E6D0(void* pFirst, void* pSecond)
        : Panel_140D3E6D0(pFirst, pSecond), tIntro("d2intro"), tAct2("act2/Act02start", 15), tAct3("act3/Act03start", 15), tAct4("act4/Act04start", 15),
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

// 0x0000000140D3E6D0
Cinematics_140D3E6D0* sub_0000000140D3E6D0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = ((Allocator_140D3E6D0*)g_0000000141A87F18)->Allocate(sizeof(Cinematics_140D3E6D0), 4);
    return pMemory ? new (pMemory) Cinematics_140D3E6D0(pFirst, pSecond) : nullptr;
}
