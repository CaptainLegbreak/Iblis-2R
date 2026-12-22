#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
// non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.
__declspec(noalias) IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    // non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.
    __declspec(noalias) void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

// A 0x58-byte payload whose first member is an owned buffer (capacity negative when not owned).
struct Payload_14051EDB0
{
    void* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10
    char a18[0x58 - 0x18];

  // non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.
  __declspec(noalias)   Payload_14051EDB0(const Payload_14051EDB0& other);   // 0x000000014051EDB0
    Payload_14051EDB0& operator=(Payload_14051EDB0& other)
    {
        ((String_140088E90*)this)->MoveFrom(*(String_140088E90*)&other);
        return *this;
    }

    ~Payload_14051EDB0()
    {
        if (nCapacity >= 0)
        {
            // non-original: the volatile read keeps the load before the call, as in the original.
            void* pMemory = *(void* volatile*)&pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Pair_140577560
{
    int x, y, z;
};

// One 0x70-byte entry: the payload and its plain fields.
struct Entry_140577560
{
    Payload_14051EDB0 tPayload;     // 0x00
    int n58;                        // 0x58
    Pair_140577560 t5C;             // 0x5C
    bool b68;                       // 0x68

    Entry_140577560(Entry_140577560& other)
        : tPayload(other.tPayload), n58(other.n58), t5C(other.t5C), b68(other.b68) {}
    Entry_140577560& operator=(Entry_140577560& other)
    {
        tPayload = other.tPayload;
        n58 = other.n58;
        t5C = other.t5C;
        b68 = other.b68;
        return *this;
    }
};

struct Owner_140577560
{
    char a00[0x38];
    Entry_140577560* pEntries;      // 0x38
};

// Swaps the entries at two indices.
// 0x0000000140577560
void sub_0000000140577560(Owner_140577560* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_140577560* pFirst = &pThis->pEntries[nFirst];
    Entry_140577560* pSecond = &pThis->pEntries[nSecond];
    Entry_140577560 tSaved(*pFirst);
    *pFirst = *pSecond;
    *pSecond = tSaved;
}
