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

// A 0x58-byte payload whose first member is an owned buffer (capacity negative when not owned).
struct Payload_1404B0A80
{
    void* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10
    char a18[0x58 - 0x18];

    Payload_1404B0A80(const Payload_1404B0A80& other);   // 0x00000001404B0A80

    ~Payload_1404B0A80()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Owner_1405310C0
{
    char a00[0x38];
    Payload_1404B0A80* pBegin;              // 0x38
    Payload_1404B0A80* pEnd;                // 0x40
};

// Removes the payload at the index by moving a copy of the last one into its place.
// 0x00000001405310C0
void sub_00000001405310C0(Owner_1405310C0* pThis, unsigned long long nIndex)
{
    Payload_1404B0A80 tLast(pThis->pEnd[-1]);
    ((String_14007A040*)(&pThis->pBegin[nIndex]))->MoveFrom(*(String_14007A040*)(&tLast));
    (pThis->pEnd - 1)->~Payload_1404B0A80();
    --pThis->pEnd;
}
