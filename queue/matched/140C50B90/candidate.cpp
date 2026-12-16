extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80

struct Message_1411765B0
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20

    void MergeFrom(const Message_1411765B0* pFrom);   // 0x00000001411765B0
};

// Repeated field of messages: the capacity's top bit marks storage it does not own.
struct Array_0000000140C50B90
{
    Message_1411765B0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};
void sub_0000000140C51C60(Array_0000000140C50B90* pArray, unsigned long long nCapacity);   // 0x0000000140C51C60

// Appends a copy of pFrom and returns the new element, growing the array by one when it is full.
// 0x0000000140C50B90
Message_1411765B0* sub_0000000140C50B90(Array_0000000140C50B90* pArray, const Message_1411765B0* pFrom)
{
    if (pArray->nSize == pArray->nCapacity)
        sub_0000000140C51C60(pArray, pArray->nCapacity + 1);
    Message_1411765B0* pObject = &pArray->pData[pArray->nSize];
    pObject->pVtbl = g_00000001417CBF80;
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
