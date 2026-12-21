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

// A 0x58-byte payload whose first member is an owned buffer (capacity negative when not owned).
struct Payload_14051EDB0
{
    void* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10
    char a18[0x58 - 0x18];

    Payload_14051EDB0(const Payload_14051EDB0& other);   // 0x000000014051EDB0

    ~Payload_14051EDB0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Owner_14059F9F0
{
    char a00[0x38];
    Payload_14051EDB0* pBegin;              // 0x38
    Payload_14051EDB0* pEnd;                // 0x40
};

// Removes the payload at the index by moving a copy of the last one into its place.
// 0x000000014059F9F0
void sub_000000014059F9F0(Owner_14059F9F0* pThis, unsigned long long nIndex)
{
    Payload_14051EDB0 tLast(pThis->pEnd[-1]);
    ((String_140088E90*)(&pThis->pBegin[nIndex]))->MoveFrom(*(String_140088E90*)(&tLast));
    (pThis->pEnd - 1)->~Payload_14051EDB0();
    --pThis->pEnd;
}
