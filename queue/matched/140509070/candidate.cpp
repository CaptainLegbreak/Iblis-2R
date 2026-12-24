#include <intrin.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct SharedPtr_1404D9940;
void sub_00000001404D9940(SharedPtr_1404D9940* pFirst, SharedPtr_1404D9940* pLast);   // 0x00000001404D9940

struct Element_14050F030
{
    char _unk0x00[0x10];
};

struct Member38_14050F630
{
    Element_14050F030* pData;
    unsigned long long nCount;
    long long nCapacity;
};

struct Tail_1406A0ED0
{
    int nFlags;                             // 0x00
    void* pContext;                         // 0x08
};
struct Record_1406A0ED0
{
    Member38_14050F630 tArray;              // 0x00
    Element_14050F030 aStorage[4];          // 0x18
    Tail_1406A0ED0 tTail;                   // 0x58
};
// noalias (non-original): link-time code generation knew that it keeps no pointer to the temporary.
__declspec(noalias) void sub_0000000140510310(Member38_14050F630* pThis, Member38_14050F630* pRight);   // 0x0000000140510310
struct Outer_14050F030;
Outer_14050F030* sub_000000014050F030(Outer_14050F030* pThis, Outer_14050F030* pRight);   // 0x000000014050F030

// Moves an array's elements over, after giving back what the target held.
__forceinline void MoveArray(Member38_14050F630* pArray, Member38_14050F630* pFrom)
{
    if (pArray != pFrom)
    {
        sub_00000001404D9940((SharedPtr_1404D9940*)pArray->pData, (SharedPtr_1404D9940*)(pArray->pData + pArray->nCount));
        if (pArray->nCapacity >= 0)
        {
            void* pMemory = pArray->pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pArray->pData = nullptr;
        }
        sub_0000000140510310(pArray, pFrom);
    }
}

struct Owner_140509070
{
    char aUnk00[0x38];
    Record_1406A0ED0* pFirst;               // 0x38
};

// Swaps two entries of the vector of 0x68-byte records through a temporary.
// 0x0000000140509070
void sub_0000000140509070(Owner_140509070* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Record_1406A0ED0* pA = &pThis->pFirst[nFirst];
    Record_1406A0ED0* pB = &pThis->pFirst[nSecond];

    Record_1406A0ED0 tTemp;
    tTemp.tArray.pData = tTemp.aStorage;
    tTemp.tArray.nCount = 0;
    tTemp.tArray.nCapacity = 0x8000000000000004ull;
    sub_0000000140510310(&tTemp.tArray, &pA->tArray);
    tTemp.tTail.nFlags = pA->tTail.nFlags;
    tTemp.tTail.pContext = pA->tTail.pContext;

    sub_000000014050F030((Outer_14050F030*)pA, (Outer_14050F030*)pB);

    MoveArray(&pB->tArray, &tTemp.tArray);
    // non-original: the barrier and the order of the reads. Link-time code generation knew that pB is not the temporary,
    // so it read the temporary's range before it wrote to pB.
    int nFlags = tTemp.tTail.nFlags;
    _ReadWriteBarrier();
    Element_14050F030* pData = tTemp.tArray.pData;
    Element_14050F030* pEnd = pData + tTemp.tArray.nCount;
    pB->tTail.nFlags = nFlags;
    pB->tTail.pContext = tTemp.tTail.pContext;

    sub_00000001404D9940((SharedPtr_1404D9940*)pData, (SharedPtr_1404D9940*)pEnd);
    if (tTemp.tArray.nCapacity >= 0)
    {
        void* pMemory = tTemp.tArray.pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}
