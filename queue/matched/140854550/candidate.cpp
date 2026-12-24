#include <intrin.h>

struct Block_140854550
{
    float a[4];
};

struct Pair_140854550
{
    float x;
    float y;
};

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

struct View_1400F2880
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
};

String_1400357E0* sub_00000001400F2880(String_1400357E0* pString, const View_1400F2880* pView);   // 0x00000001400F2880

struct BigString_140854550
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[0xA0];             // 0x18

    BigString_140854550(const BigString_140854550& tOther)
    {
        sub_00000001400F2880(reinterpret_cast<String_1400357E0*>(this), reinterpret_cast<const View_1400F2880*>(&tOther));
    }
};

struct Shared_140854550
{
    volatile long nRefs;            // 0x00
};

struct Linked_140854550
{
    char _unk0x00[0xC4];
    volatile long nRefs;            // 0xC4
};

template <class T>
struct Ref_140854550
{
    T* p;

    Ref_140854550(const Ref_140854550& tOther) : p(tOther.p)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nRefs, 1);
    }
};

struct Object_140854550
{
    int                      n0;       // 0x0
    int                      n4;       // 0x4
    Block_140854550          t8;       // 0x8
    Block_140854550          t18;      // 0x18
    int                      n28;      // 0x28
    int                      n2C;      // 0x2C
    Block_140854550          t30;      // 0x30
    int                      n40;      // 0x40
    int                      n44;      // 0x44
    int                      n48;      // 0x48
    Pair_140854550           t4C;      // 0x4C
    Block_140854550          t54;      // 0x54
    int                      n64;      // 0x64
    int                      n68;      // 0x68
    Pair_140854550           t6C;      // 0x6C
    int                      n74;      // 0x74
    int                      n78;      // 0x78
    int                      n7C;      // 0x7C
    int                      n80;      // 0x80
    int                      n84;      // 0x84
    int                      n88;      // 0x88
    Pair_140854550           t8C;      // 0x8C
    int                      n94;      // 0x94
    Pair_140854550           t98;      // 0x98
    int                      nA0;      // 0xA0
    Pair_140854550           tA4;      // 0xA4
    int                      nAC;      // 0xAC
    Pair_140854550           tB0;      // 0xB0
    int                      nB8;      // 0xB8
    int                      nBC;      // 0xBC
    int                      nC0;      // 0xC0
    int                      nC4;      // 0xC4
    int                      nC8;      // 0xC8
    int                      nCC;      // 0xCC
    int                      nD0;      // 0xD0
    int                      nD4;      // 0xD4
    int                      nD8;      // 0xD8
    int                      nDC;      // 0xDC
    int                      nE0;      // 0xE0
    int                      nE4;      // 0xE4
    Pair_140854550           tE8;      // 0xE8
    int                      nF0;      // 0xF0
    int                      nF4;      // 0xF4
    int                      nF8;      // 0xF8
    Pair_140854550           tFC;      // 0xFC
    int                      n104;     // 0x104
    int                      n108;     // 0x108
    int                      n10C;     // 0x10C
    BigString_140854550 tName;          // 0x110
    Ref_140854550<Shared_140854550> tShared;   // 0x1C8
    int n1D0;                           // 0x1D0
    int n1D4;                           // 0x1D4
    int n1D8;                           // 0x1D8
    int n1DC;                           // 0x1DC
    Ref_140854550<Linked_140854550> tLinked;   // 0x1E0

    Object_140854550(const Object_140854550& tOther);
};

// 0x0000000140854550
Object_140854550::Object_140854550(const Object_140854550& tOther) = default;
