#include <utility>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
 IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a 128-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_140533B80
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
    char aBuffer[0x80];                 // 0x18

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

struct Head_140533C00
{
    unsigned long long aValues[4];      // 0x00
};

struct Object_140533C00
{
    Head_140533C00 tHead;               // 0x00
    void* p20;                          // 0x20
    Inner_140533B80 tInner;             // 0x28
    int nC0;                            // 0xC0
    float nC4;                          // 0xC4
    int nC8;                            // 0xC8
    float nCC;                          // 0xCC
    unsigned char bD0;                  // 0xD0

    Object_140533C00(Object_140533C00&& o)
        : tHead(o.tHead), p20(o.p20), tInner(std::move(o.tInner)), nC0(o.nC0), nC4(o.nC4), nC8(o.nC8), nCC(o.nCC), bD0(o.bD0)
    {
    }
};
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) Object_140533C00* sub_0000000140533C00(Object_140533C00* pThis, const Object_140533C00* pOther);   // 0x0000000140533C00

struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;

    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

struct Owner_1405308D0
{
    char pad00[0x38];
    Object_140533C00* pBegin;           // 0x38
};

// Swaps two records by moving through a temporary.
// 0x00000001405308D0
void sub_00000001405308D0(Owner_1405308D0* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Object_140533C00* pA = &pThis->pBegin[nFirst];
    Object_140533C00* pB = &pThis->pBegin[nSecond];
    Object_140533C00 tTemp(std::move(*pA));
    sub_0000000140533C00(pA, pB);
    pB->tHead = tTemp.tHead;
    pB->p20 = tTemp.p20;
    reinterpret_cast<String_14007A040*>(&pB->tInner)->MoveFrom(reinterpret_cast<String_14007A040&>(tTemp.tInner));
    pB->nC0 = tTemp.nC0;
    pB->nC4 = tTemp.nC4;
    pB->nC8 = tTemp.nC8;
    pB->nCC = tTemp.nCC;
    pB->bD0 = tTemp.bD0;
}
