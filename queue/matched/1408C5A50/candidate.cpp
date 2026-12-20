#include <intrin.h>

struct Block_1408C5A50
{
    float a[4];
};

struct Pair_1408C5A50
{
    float x;
    float y;
};

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

struct View_140111C30
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
};

String_140035890* sub_0000000140111C30(String_140035890* pString, const View_140111C30* pView);   // 0x0000000140111C30

struct BigString_1408C5A50
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[0xA0];             // 0x18

    BigString_1408C5A50(const BigString_1408C5A50& tOther)
    {
        sub_0000000140111C30(reinterpret_cast<String_140035890*>(this), reinterpret_cast<const View_140111C30*>(&tOther));
    }
};

struct Shared_1408C5A50
{
    volatile long nRefs;            // 0x00
};

struct Linked_1408C5A50
{
    char _unk0x00[0xC4];
    volatile long nRefs;            // 0xC4
};

template <class T>
struct Ref_1408C5A50
{
    T* p;

    Ref_1408C5A50(const Ref_1408C5A50& tOther) : p(tOther.p)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nRefs, 1);
    }
};

struct Object_1408C5A50
{
    int                      n0;       // 0x0
    int                      n4;       // 0x4
    Block_1408C5A50          t8;       // 0x8
    Block_1408C5A50          t18;      // 0x18
    int                      n28;      // 0x28
    int                      n2C;      // 0x2C
    Block_1408C5A50          t30;      // 0x30
    int                      n40;      // 0x40
    int                      n44;      // 0x44
    int                      n48;      // 0x48
    Pair_1408C5A50           t4C;      // 0x4C
    Block_1408C5A50          t54;      // 0x54
    int                      n64;      // 0x64
    int                      n68;      // 0x68
    Pair_1408C5A50           t6C;      // 0x6C
    int                      n74;      // 0x74
    int                      n78;      // 0x78
    int                      n7C;      // 0x7C
    int                      n80;      // 0x80
    int                      n84;      // 0x84
    int                      n88;      // 0x88
    Pair_1408C5A50           t8C;      // 0x8C
    int                      n94;      // 0x94
    Pair_1408C5A50           t98;      // 0x98
    int                      nA0;      // 0xA0
    Pair_1408C5A50           tA4;      // 0xA4
    int                      nAC;      // 0xAC
    Pair_1408C5A50           tB0;      // 0xB0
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
    Pair_1408C5A50           tE8;      // 0xE8
    int                      nF0;      // 0xF0
    int                      nF4;      // 0xF4
    int                      nF8;      // 0xF8
    Pair_1408C5A50           tFC;      // 0xFC
    int                      n104;     // 0x104
    int                      n108;     // 0x108
    int                      n10C;     // 0x10C
    BigString_1408C5A50 tName;          // 0x110
    Ref_1408C5A50<Shared_1408C5A50> tShared;   // 0x1C8
    int n1D0;                           // 0x1D0
    int n1D4;                           // 0x1D4
    int n1D8;                           // 0x1D8
    int n1DC;                           // 0x1DC
    Ref_1408C5A50<Linked_1408C5A50> tLinked;   // 0x1E0

    Object_1408C5A50(const Object_1408C5A50& tOther);
};

// 0x00000001408C5A50
Object_1408C5A50::Object_1408C5A50(const Object_1408C5A50& tOther) = default;
