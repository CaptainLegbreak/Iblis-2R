#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

struct String_1400357E0;
String_1400357E0* sub_0000000140172BD0(String_1400357E0* pTo, String_1400357E0* pFrom);   // 0x0000000140172BD0

// A 0x48-byte payload whose first member is an owned buffer (capacity negative when not owned).
struct Payload_1404B0A80
{
    void* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10
    char a18[0x48 - 0x18];

    Payload_1404B0A80(Payload_1404B0A80& other) { sub_0000000140172BD0((String_1400357E0*)this, (String_1400357E0*)&other); }
    Payload_1404B0A80& operator=(Payload_1404B0A80& other)
    {
        ((String_14007A040*)this)->MoveFrom(*(String_14007A040*)&other);
        return *this;
    }

    ~Payload_1404B0A80()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

#pragma pack(push, 4)
struct Pair_140532210
{
    double d;
};
#pragma pack(pop)

// One 0x60-byte entry: the payload and its plain fields.
struct Entry_140532210
{
    Payload_1404B0A80 tPayload;     // 0x00
    Pair_140532210 t48;             // 0x48
    int n50;                        // 0x50
    Pair_140532210 t54;             // 0x54
    int n5C;                        // 0x5C

    Entry_140532210(Entry_140532210& other)
        : tPayload(other.tPayload), t48(other.t48), n50(other.n50), t54(other.t54), n5C(other.n5C) {}
    Entry_140532210& operator=(Entry_140532210& other)
    {
        tPayload = other.tPayload;
        t48 = other.t48;
        n50 = other.n50;
        t54 = other.t54;
        n5C = other.n5C;
        return *this;
    }
};

struct Owner_140532210
{
    char a00[0x38];
    Entry_140532210* pEntries;      // 0x38
};

// Swaps the entries at two indices.
// 0x0000000140532210
void sub_0000000140532210(Owner_140532210* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_140532210* pFirst = &pThis->pEntries[nFirst];
    Entry_140532210* pSecond = &pThis->pEntries[nSecond];
    {
        Entry_140532210 tSaved(*pFirst);
        *pFirst = *pSecond;
        *pSecond = tSaved;
    }
}
