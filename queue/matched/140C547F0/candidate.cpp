#include <string.h>
struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern void* g_00000001417CBD98[];   // 0x00000001417CBD98

struct Message_0000000141175800
{
    unsigned char head[8];
    unsigned char internal_metadata[8];
    unsigned int has_bits;
    unsigned char pad_14[4];
    unsigned int f_18;
    void MergeFrom(const Message_0000000141175800& from);   // 0x0000000141175800
};

struct IMessage_140C38D90
{
    virtual void Destroy(int nFlags);
};

struct Element_140C38D90
{
    const void* pVtbl;                          // 0x00
    void* p08;                                  // 0x08
    int n10;                                    // 0x10
    int n14;                                    // 0x14
    int n18;                                    // 0x18
    int n1C;                                    // 0x1C
};

struct Array_140C38D90
{
    Element_140C38D90* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    __declspec(noalias) void Reserve(unsigned long long nRequired);   // 0x0000000140C38D90
};

__declspec(noalias) void sub_0000000140C47BA0(void* pObject, Array_140C38D90* pArray);   // 0x0000000140C47BA0
// iblis: differs this call site passes the array of messages to queue

struct Client_140C547F0
{
    char pad000[0xF0];
    char aQueue[8];                         // 0x0F0
};
struct Sender_140C547F0
{
    Client_140C547F0* pClient;              // 0x00
    char pad08[0x18];
    bool bSent;                             // 0x20
};

// Queues one message (a copy of the given one) on the client and marks the sender as having sent.
// 0x0000000140C547F0
void sub_0000000140C547F0(Sender_140C547F0* pThis, void* pUnused, const Message_0000000141175800* pMessage)
{
    Array_140C38D90 tArray;
    tArray.pData = 0;
    tArray.nCount = 0;
    *(unsigned long long*)((char*)&tArray + 0x10) = 0;
    tArray.Reserve(1);
    unsigned long long nIndex = tArray.nCount;
    Element_140C38D90* pDest = &tArray.pData[nIndex];
    pDest->pVtbl = g_00000001417CBD98;
    pDest->p08 = 0;
    pDest->n14 = 0;
    pDest->n18 = 0;
    memset(&pDest->n10, 0, sizeof(pDest->n10));
    ((Message_0000000141175800*)pDest)->MergeFrom(*pMessage);
    tArray.nCount = nIndex + 1;
    sub_0000000140C47BA0(pThis->pClient->aQueue, &tArray);
    pThis->bSent = true;
    Element_140C38D90* pLast = tArray.pData + tArray.nCount;
    for (Element_140C38D90* p = tArray.pData; p != pLast; ++p)
        ((IMessage_140C38D90*)p)->Destroy(0);
    if (!tArray.bNotOwned)
    {
        Element_140C38D90* pOld = tArray.pData;
        IAllocator_415AEB00* pFreeAllocator = sub_0000000140BB4BD0();
        pFreeAllocator->pVtbl->Free(pFreeAllocator, pOld);
    }
}
