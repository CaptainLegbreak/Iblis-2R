#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
// non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.
__declspec(noalias) IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    // non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.
    __declspec(noalias) void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

// A 0x58-byte payload whose first member is an owned buffer (capacity negative when not owned).
struct Payload_1404B0A80
{
    void* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10
    char a18[0x58 - 0x18];

  // non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.
  __declspec(noalias)   Payload_1404B0A80(const Payload_1404B0A80& other);   // 0x00000001404B0A80
    Payload_1404B0A80& operator=(Payload_1404B0A80& other)
    {
        ((String_14007A040*)this)->MoveFrom(*(String_14007A040*)&other);
        return *this;
    }

    ~Payload_1404B0A80()
    {
        if (nCapacity >= 0)
        {
            // non-original: the volatile read keeps the load before the call, as in the original.
            void* pMemory = *(void* volatile*)&pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Pair_140508B50
{
    int x, y, z;
};

// One 0x70-byte entry: the payload and its plain fields.
struct Entry_140508B50
{
    Payload_1404B0A80 tPayload;     // 0x00
    int n58;                        // 0x58
    Pair_140508B50 t5C;             // 0x5C
    bool b68;                       // 0x68

    Entry_140508B50(Entry_140508B50& other)
        : tPayload(other.tPayload), n58(other.n58), t5C(other.t5C), b68(other.b68) {}
    Entry_140508B50& operator=(Entry_140508B50& other)
    {
        tPayload = other.tPayload;
        n58 = other.n58;
        t5C = other.t5C;
        b68 = other.b68;
        return *this;
    }
};

struct Owner_140508B50
{
    char a00[0x38];
    Entry_140508B50* pEntries;      // 0x38
};

// Swaps the entries at two indices.
// 0x0000000140508B50
void sub_0000000140508B50(Owner_140508B50* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_140508B50* pFirst = &pThis->pEntries[nFirst];
    Entry_140508B50* pSecond = &pThis->pEntries[nSecond];
    Entry_140508B50 tSaved(*pFirst);
    *pFirst = *pSecond;
    *pSecond = tSaved;
}
