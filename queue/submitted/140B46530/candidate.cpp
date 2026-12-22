typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548

struct Handle_1414F5FB0;
void sub_0000000140B85790(void* pHandle);   // 0x0000000140B85790

struct Node_140B46530
{
    void* pData;                            // 0x00
    Node_140B46530* pNext;                  // 0x08
};

struct Entry_140B464B0
{
    unsigned int nKey;                      // 0x00
    char pad04[0x08 - 0x04];
    Node_140B46530* pList;                  // 0x08
    unsigned int nUses;                     // 0x10
    bool bKeep;                             // 0x14
    char pad15[0x18 - 0x15];
};
struct HashMap_140B464B0;
Entry_140B464B0* sub_0000000140B464B0(HashMap_140B464B0* pMap, const unsigned int* pKey);   // 0x0000000140B464B0
void sub_0000000140B46350(HashMap_140B464B0* pMap, const unsigned int* pKey);   // 0x0000000140B46350

struct Pool_140B46530
{
    char pad0[0x110];
    char aShares[0x28];                     // 0x110
};

struct Allocator_140B46530
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);       // 0x20
};

struct Request_140B46530
{
    char pad0[0x08];
    Pool_140B46530* pPool;                  // 0x08
    char pad10[0x18 - 0x10];
    unsigned int nShare;                    // 0x18
    char pad1C[0x20 - 0x1C];
    unsigned long long nAllocator;          // 0x20  bit 0: not owned
    void* pBuffer;                          // 0x28
    char pad30[0x48 - 0x30];
    Handle_1414F5FB0* pHandle;              // 0x48
};

struct Owner_140B46530
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(Request_140B46530* pRequest);   // 0x20

    void Release(Request_140B46530* pRequest);
};

// Frees a request: cleans up its handle, drops its use of the shared entry (freeing the entry's list on the last
// use), frees its buffer, then the request itself.
// 0x0000000140B46530
void Owner_140B46530::Release(Request_140B46530* pRequest)
{
    if (!pRequest)
        return;
    if (Handle_1414F5FB0* pHandle = pRequest->pHandle)
    {
        Handle_1414F5FB0* pCopy = pHandle;
        sub_0000000140B85790(&pCopy);
        if (pRequest->nShare != (unsigned int)-1)
        {
            Pool_140B46530* pPool = pRequest->pPool;
            Entry_140B464B0* pEntry = sub_0000000140B464B0((HashMap_140B464B0*)pPool->aShares, &pRequest->nShare);
            if (pEntry && --pEntry->nUses == 0 && !pEntry->bKeep)
            {
                for (Node_140B46530* pNode = pEntry->pList; pNode; )
                {
                    Node_140B46530* pNext = pNode->pNext;
                    gpfn_0000000141997548(pNode->pData);
                    pNode->pData = nullptr;
                    gpfn_0000000141997548(pNode);
                    pNode = pNext;
                }
                sub_0000000140B46350((HashMap_140B464B0*)pPool->aShares, &pRequest->nShare);
            }
        }
    }
    if (!(*(unsigned char*)&pRequest->nAllocator & 1))
        ((Allocator_140B46530*)(pRequest->nAllocator & ~1ull))->Free(pRequest->pBuffer);
    Free(pRequest);
}
