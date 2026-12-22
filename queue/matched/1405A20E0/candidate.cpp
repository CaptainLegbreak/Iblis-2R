#include <intrin.h>

struct Block_1405A20E0
{
    float a[4];
};

struct Pair_1405A20E0
{
    float x;
    float y;
};

struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

struct BigString_1405A20E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[0xA0];             // 0x18

    BigString_1405A20E0& operator=(BigString_1405A20E0&& tOther)
    {
        reinterpret_cast<String_140088E90*>(this)->MoveFrom(reinterpret_cast<String_140088E90&>(tOther));
        return *this;
    }
};

void sub_000000014084CCB0(void* pObject);   // 0x000000014084CCB0
void sub_000000014091C340(void* pObject);   // 0x000000014091C340
// iblis: differs the call passes the object to release in rcx, so it takes one pointer argument

struct SharedRef_1405A20E0
{
    void* p;

    SharedRef_1405A20E0& operator=(SharedRef_1405A20E0&& tOther)
    {
        if (p)
            sub_000000014084CCB0(p);
        p = tOther.p;
        tOther.p = nullptr;
        return *this;
    }
};

struct LinkedRef_1405A20E0
{
    void* p;

    LinkedRef_1405A20E0& operator=(LinkedRef_1405A20E0&& tOther)
    {
        if (p)
            sub_000000014091C340(p);
        p = tOther.p;
        tOther.p = nullptr;
        return *this;
    }
};

struct Object_1405A20E0
{
    int                      n0;       // 0x0
    int                      n4;       // 0x4
    Block_1405A20E0          t8;       // 0x8
    Block_1405A20E0          t18;      // 0x18
    int                      n28;      // 0x28
    int                      n2C;      // 0x2C
    Block_1405A20E0          t30;      // 0x30
    int                      n40;      // 0x40
    int                      n44;      // 0x44
    int                      n48;      // 0x48
    Pair_1405A20E0           t4C;      // 0x4C
    Block_1405A20E0          t54;      // 0x54
    int                      n64;      // 0x64
    int                      n68;      // 0x68
    Pair_1405A20E0           t6C;      // 0x6C
    int                      n74;      // 0x74
    int                      n78;      // 0x78
    int                      n7C;      // 0x7C
    int                      n80;      // 0x80
    int                      n84;      // 0x84
    int                      n88;      // 0x88
    Pair_1405A20E0           t8C;      // 0x8C
    int                      n94;      // 0x94
    Pair_1405A20E0           t98;      // 0x98
    int                      nA0;      // 0xA0
    Pair_1405A20E0           tA4;      // 0xA4
    int                      nAC;      // 0xAC
    Pair_1405A20E0           tB0;      // 0xB0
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
    Pair_1405A20E0           tE8;      // 0xE8
    int                      nF0;      // 0xF0
    int                      nF4;      // 0xF4
    int                      nF8;      // 0xF8
    Pair_1405A20E0           tFC;      // 0xFC
    int                      n104;     // 0x104
    int                      n108;     // 0x108
    int                      n10C;     // 0x10C
    BigString_1405A20E0 tName;          // 0x110
    SharedRef_1405A20E0 tShared;   // 0x1C8
    int n1D0;                           // 0x1D0
    int n1D4;                           // 0x1D4
    int n1D8;                           // 0x1D8
    int n1DC;                           // 0x1DC
    LinkedRef_1405A20E0 tLinked;   // 0x1E0

    Object_1405A20E0& operator=(Object_1405A20E0&& tOther);
};

// 0x00000001405A20E0
Object_1405A20E0& Object_1405A20E0::operator=(Object_1405A20E0&& tOther) = default;
