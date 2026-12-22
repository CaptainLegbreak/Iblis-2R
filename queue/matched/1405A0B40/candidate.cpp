#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

struct String_140035890;
String_140035890* sub_00000001401B0520(String_140035890* pTo, String_140035890* pFrom);   // 0x00000001401B0520

// A 0x48-byte payload whose first member is an owned buffer (capacity negative when not owned).
struct Payload_14051EDB0
{
    void* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10
    char a18[0x48 - 0x18];

    Payload_14051EDB0(Payload_14051EDB0& other) { sub_00000001401B0520((String_140035890*)this, (String_140035890*)&other); }
    Payload_14051EDB0& operator=(Payload_14051EDB0& other)
    {
        ((String_140088E90*)this)->MoveFrom(*(String_140088E90*)&other);
        return *this;
    }

    ~Payload_14051EDB0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

#pragma pack(push, 4)
struct Pair_1405A0B40
{
    double d;
};
#pragma pack(pop)

// One 0x60-byte entry: the payload and its plain fields.
struct Entry_1405A0B40
{
    Payload_14051EDB0 tPayload;     // 0x00
    Pair_1405A0B40 t48;             // 0x48
    int n50;                        // 0x50
    Pair_1405A0B40 t54;             // 0x54
    int n5C;                        // 0x5C

    Entry_1405A0B40(Entry_1405A0B40& other)
        : tPayload(other.tPayload), t48(other.t48), n50(other.n50), t54(other.t54), n5C(other.n5C) {}
    Entry_1405A0B40& operator=(Entry_1405A0B40& other)
    {
        tPayload = other.tPayload;
        t48 = other.t48;
        n50 = other.n50;
        t54 = other.t54;
        n5C = other.n5C;
        return *this;
    }
};

struct Owner_1405A0B40
{
    char a00[0x38];
    Entry_1405A0B40* pEntries;      // 0x38
};

// Swaps the entries at two indices.
// 0x00000001405A0B40
void sub_00000001405A0B40(Owner_1405A0B40* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_1405A0B40* pFirst = &pThis->pEntries[nFirst];
    Entry_1405A0B40* pSecond = &pThis->pEntries[nSecond];
    {
        Entry_1405A0B40 tSaved(*pFirst);
        *pFirst = *pSecond;
        *pSecond = tSaved;
    }
}
