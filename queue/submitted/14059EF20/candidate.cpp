#include <utility>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Head_1405A24B0
{
    unsigned long long aValues[4];              // 0x00
};

// A string with a 128-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_1405A24B0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10
    char aBuffer[0x80];                         // 0x18

  // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
  __declspec(noalias) Inner_1405A24B0(Inner_1405A24B0&& tOther);   // 0x00000001404D4A20
    ~Inner_1405A24B0()
    {
        if (nCapacity >= 0)
        {
            // non-original: volatile read, keeps the load before the allocator call where the original has it
            void* pMemory = *(void* volatile*)&pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Vector3_1405A2420
{
    float x;                                    // 0x00
    float y;                                    // 0x04
    float z;                                    // 0x08
};

// A 0xE0-byte record.
struct Object_1405A2420
{
    Head_1405A24B0 tHead;                       // 0x00
    void* p20;                                  // 0x20
    Inner_1405A24B0 tInner;                     // 0x28
    Vector3_1405A2420 tFirst;                   // 0xC0
    Vector3_1405A2420 tSecond;                  // 0xCC
    int nD8;                                    // 0xD8

    Object_1405A2420(Object_1405A2420&& o) = default;
};
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) Object_1405A2420* sub_00000001405A2420(Object_1405A2420* pThis, Object_1405A2420* pOther);   // 0x00000001405A2420

struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;

    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

// The record's move assignment, as 0x1405A2420 does it.
inline void Assign_14059EF20(Object_1405A2420* pThis, Object_1405A2420* pOther)
{
    pThis->tHead = pOther->tHead;
    pThis->p20 = pOther->p20;
    reinterpret_cast<String_140088E90*>(&pThis->tInner)->MoveFrom(reinterpret_cast<String_140088E90&>(pOther->tInner));
    pThis->tFirst = pOther->tFirst;
    pThis->tSecond = pOther->tSecond;
    pThis->nD8 = pOther->nD8;
}

struct Owner_14059EF20
{
    char unknown0x00[0x38];
    Object_1405A2420* pBegin;                   // 0x38
};

// Swaps two records by moving through a temporary.
// 0x000000014059EF20
void sub_000000014059EF20(Owner_14059EF20* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Object_1405A2420* pA = &pThis->pBegin[nFirst];
    Object_1405A2420* pB = &pThis->pBegin[nSecond];
    Object_1405A2420 tTemp(std::move(*pA));
    sub_00000001405A2420(pA, pB);
    Assign_14059EF20(pB, &tTemp);
}
