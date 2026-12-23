struct Allocator_1404EE360;

struct AllocatorVTable_1404EE360
{
    void (*pfUnk00)();
    void* (*pfAlloc)(Allocator_1404EE360* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
    void (*pfUnk10)();
    void (*pfUnk18)();
    void (*pfFree)(Allocator_1404EE360* pAllocator, void* pMemory);
};

struct Allocator_1404EE360
{
    const AllocatorVTable_1404EE360* pVTable;
};

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct ByteVector_140104BA0 { char* pData; unsigned long long nSize; };
unsigned char* sub_000000014024D890(ByteVector_140104BA0* pVector, unsigned char* pWhere, const unsigned char* pFirst, const unsigned char* pLast);   // 0x000000014024D890

struct Node_1404EE360
{
    Node_1404EE360* pNext;                  // 0x00
};

struct Pool_1404EE360;
void sub_00000001404FD9A0(Pool_1404EE360* pPool);   // 0x00000001404FD9A0

struct State_1404EE360
{
    char pad00[0x14];
    int n14;                                // 0x14
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    unsigned long long nBucketCount;        // 0x40
    Node_1404EE360** ppBuckets;             // 0x48
    unsigned long long nSize;               // 0x50
    char pad58[0x60 - 0x58];
    char tPool[0x2F0 - 0x60];               // 0x60
    bool bFlag;                             // 0x2F0
    char pad2F1[0x2F8 - 0x2F1];
    ByteVector_140104BA0 tBufferA;              // 0x2F8
    char pad308[0x10310 - 0x308];
    ByteVector_140104BA0 tBufferB;              // 0x10310
    char pad10320[0x20330 - 0x10320];
    int n20330;                             // 0x20330
};

// 0x00000001404EE360
void sub_00000001404EE360(State_1404EE360* pState)
{
    pState->n14 = 0;
    pState->p18 = nullptr;
    pState->p20 = nullptr;
    pState->p28 = nullptr;
    pState->p30 = nullptr;
    pState->p38 = nullptr;
    if (pState->ppBuckets)
    {
        for (unsigned long long i = 0; i < pState->nBucketCount; ++i)
        {
            Node_1404EE360* pNode = pState->ppBuckets[i];
            while (pNode)
            {
                Node_1404EE360* pNext = pNode->pNext;
                Allocator_1404EE360* pAllocator = (Allocator_1404EE360*)sub_0000000140BB4BD0();
                pAllocator->pVTable->pfFree(pAllocator, pNode);
                pNode = pNext;
            }
            pState->ppBuckets[i] = nullptr;
        }
    }
    pState->nSize = 0;
    sub_00000001404FD9A0((Pool_1404EE360*)pState->tPool);
    pState->bFlag = false;

    ByteVector_140104BA0* pBuffer = &pState->tBufferA;
    pBuffer->nSize = 0;
    sub_000000014024D890(pBuffer, (unsigned char*)(pBuffer->pData + pBuffer->nSize), nullptr, nullptr);
    pBuffer = &pState->tBufferB;
    pBuffer->nSize = 0;
    sub_000000014024D890(pBuffer, (unsigned char*)(pBuffer->pData + pBuffer->nSize), nullptr, nullptr);
    pState->n20330 = 0;
}
