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
__declspec(noalias) IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Head_140533B80
{
    unsigned long long aValues[4];              // 0x00
};

// A string with a 128-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_140533B80
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10
    char aBuffer[0x80];                         // 0x18

  // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
  __declspec(noalias) Inner_140533B80(Inner_140533B80&& tOther);   // 0x0000000140488300
    ~Inner_140533B80()
    {
        if (nCapacity >= 0)
        {
            // non-original: volatile read, keeps the load before the allocator call where the original has it
            void* pMemory = *(void* volatile*)&pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Vector3_140533AF0
{
    float x;                                    // 0x00
    float y;                                    // 0x04
    float z;                                    // 0x08
};

// A 0xE0-byte record.
struct Object_140533AF0
{
    Head_140533B80 tHead;                       // 0x00
    void* p20;                                  // 0x20
    Inner_140533B80 tInner;                     // 0x28
    Vector3_140533AF0 tFirst;                   // 0xC0
    Vector3_140533AF0 tSecond;                  // 0xCC
    int nD8;                                    // 0xD8

    Object_140533AF0(Object_140533AF0&& o) = default;
};
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) Object_140533AF0* sub_0000000140533AF0(Object_140533AF0* pThis, Object_140533AF0* pOther);   // 0x0000000140533AF0

struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;

    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

// The record's move assignment, as 0x140533AF0 does it.
inline void Assign_1405305F0(Object_140533AF0* pThis, Object_140533AF0* pOther)
{
    pThis->tHead = pOther->tHead;
    pThis->p20 = pOther->p20;
    reinterpret_cast<String_14007A040*>(&pThis->tInner)->MoveFrom(reinterpret_cast<String_14007A040&>(pOther->tInner));
    pThis->tFirst = pOther->tFirst;
    pThis->tSecond = pOther->tSecond;
    pThis->nD8 = pOther->nD8;
}

struct Owner_1405305F0
{
    char unknown0x00[0x38];
    Object_140533AF0* pBegin;                   // 0x38
};

// Swaps two records by moving through a temporary.
// 0x00000001405305F0
void sub_00000001405305F0(Owner_1405305F0* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Object_140533AF0* pA = &pThis->pBegin[nFirst];
    Object_140533AF0* pB = &pThis->pBegin[nSecond];
    Object_140533AF0 tTemp(std::move(*pA));
    sub_0000000140533AF0(pA, pB);
    Assign_1405305F0(pB, &tTemp);
}
