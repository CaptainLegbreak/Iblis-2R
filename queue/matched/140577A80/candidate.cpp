#include <intrin.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct SharedPtr_140548190;
void sub_0000000140548190(SharedPtr_140548190* pFirst, SharedPtr_140548190* pLast);   // 0x0000000140548190

struct Element_14057DA40
{
    char _unk0x00[0x10];
};

struct Member38_14057E040
{
    Element_14057DA40* pData;
    unsigned long long nCount;
    long long nCapacity;
};

struct Tail_140710BD0
{
    int nFlags;                             // 0x00
    void* pContext;                         // 0x08
};
struct Record_140710BD0
{
    Member38_14057E040 tArray;              // 0x00
    Element_14057DA40 aStorage[4];          // 0x18
    Tail_140710BD0 tTail;                   // 0x58
};
// noalias (non-original): link-time code generation knew that it keeps no pointer to the temporary.
__declspec(noalias) void sub_000000014057ED20(Member38_14057E040* pThis, Member38_14057E040* pRight);   // 0x000000014057ED20
struct Outer_14057DA40;
Outer_14057DA40* sub_000000014057DA40(Outer_14057DA40* pThis, Outer_14057DA40* pRight);   // 0x000000014057DA40

// Moves an array's elements over, after giving back what the target held.
__forceinline void MoveArray(Member38_14057E040* pArray, Member38_14057E040* pFrom)
{
    if (pArray != pFrom)
    {
        sub_0000000140548190((SharedPtr_140548190*)pArray->pData, (SharedPtr_140548190*)(pArray->pData + pArray->nCount));
        if (pArray->nCapacity >= 0)
        {
            void* pMemory = pArray->pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pArray->pData = nullptr;
        }
        sub_000000014057ED20(pArray, pFrom);
    }
}

struct Owner_140577A80
{
    char aUnk00[0x38];
    Record_140710BD0* pFirst;               // 0x38
};

// Swaps two entries of the vector of 0x68-byte records through a temporary.
// 0x0000000140577A80
void sub_0000000140577A80(Owner_140577A80* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Record_140710BD0* pA = &pThis->pFirst[nFirst];
    Record_140710BD0* pB = &pThis->pFirst[nSecond];

    Record_140710BD0 tTemp;
    tTemp.tArray.pData = tTemp.aStorage;
    tTemp.tArray.nCount = 0;
    tTemp.tArray.nCapacity = 0x8000000000000004ull;
    sub_000000014057ED20(&tTemp.tArray, &pA->tArray);
    tTemp.tTail.nFlags = pA->tTail.nFlags;
    tTemp.tTail.pContext = pA->tTail.pContext;

    sub_000000014057DA40((Outer_14057DA40*)pA, (Outer_14057DA40*)pB);

    MoveArray(&pB->tArray, &tTemp.tArray);
    // non-original: the barrier and the order of the reads. Link-time code generation knew that pB is not the temporary,
    // so it read the temporary's range before it wrote to pB.
    int nFlags = tTemp.tTail.nFlags;
    _ReadWriteBarrier();
    Element_14057DA40* pData = tTemp.tArray.pData;
    Element_14057DA40* pEnd = pData + tTemp.tArray.nCount;
    pB->tTail.nFlags = nFlags;
    pB->tTail.pContext = tTemp.tTail.pContext;

    sub_0000000140548190((SharedPtr_140548190*)pData, (SharedPtr_140548190*)pEnd);
    if (tTemp.tArray.nCapacity >= 0)
    {
        void* pMemory = tTemp.tArray.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}
