extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
extern void* g_00000001416DE220[];   // 0x00000001416DE220

struct Message_1410F2100
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20

    void MergeFrom(const Message_1410F2100* pFrom);   // 0x00000001410F2100
};

// Repeated field of messages: the capacity's top bit marks storage it does not own.
struct Array_0000000140BD5750
{
    Message_1410F2100* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};
void sub_0000000140BD6820(Array_0000000140BD5750* pArray, unsigned long long nCapacity);   // 0x0000000140BD6820

// Appends a copy of pFrom and returns the new element, growing the array by one when it is full.
// 0x0000000140BD5750
Message_1410F2100* sub_0000000140BD5750(Array_0000000140BD5750* pArray, const Message_1410F2100* pFrom)
{
    if (pArray->nSize == pArray->nCapacity)
        sub_0000000140BD6820(pArray, pArray->nCapacity + 1);
    Message_1410F2100* pObject = &pArray->pData[pArray->nSize];
    pObject->pVtbl = g_00000001416DE220;
    pObject->pMetadata = nullptr;
    pObject->nCachedSize = 0;
    pObject->n18 = 0;
    pObject->n1C = 0;
    pObject->n20 = 0;
    memset(pObject->aHasBits, 0, sizeof(pObject->aHasBits));
    pObject->MergeFrom(pFrom);
    ++pArray->nSize;
    return pObject;
}
