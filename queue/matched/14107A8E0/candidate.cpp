// 0x000000014107A8E0  reset the session state: stop the owner's worker, apply nValue, drop the current request and
// its name, free every node of the hash table and clear the last text
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_14107D600
{
    Object_14107D600* pNext;            // 0x00
};
Object_14107D600* sub_000000014107D600(Object_14107D600* p);   // 0x000000014107D600
struct Owner_14107B820;
void sub_000000014107B820(Owner_14107B820* pOwner, int nReason);   // 0x000000014107B820

struct Worker_14107A8E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Stop();
};
struct Owner_14107A8E0
{
    char pad000[0xC0];
    Worker_14107A8E0 tWorker;           // 0xC0
    char pad0C8[0x118 - 0xC8];
    int n118;                           // 0x118
};
struct Request_14107A8E0
{
    virtual void Destroy(int bFree);
};
struct Text_14107A8E0
{
    char* pData;
    unsigned long long nSize;
    void Clear() { *pData = 0; nSize = 0; }
};
struct Table_14107A8E0
{
    unsigned long long nBuckets;        // 0x00
    Object_14107D600** pBuckets;        // 0x08
    unsigned long long nNodes;          // 0x10

    void Clear()
    {
        if (pBuckets)
        {
            for (unsigned long long i = 0; i < nBuckets; ++i)
            {
                Object_14107D600* pNode = pBuckets[i];
                while (pNode)
                {
                    Object_14107D600* pNext = pNode->pNext;
                    sub_000000014107D600(pNode);
                    sub_0000000140B3AC60()->Free(pNode);
                    pNode = pNext;
                }
                pBuckets[i] = 0;
            }
        }
        nNodes = 0;
    }
};

struct Session_14107A8E0
{
    char pad000[0x28];
    Owner_14107A8E0* pOwner;            // 0x28
    char pad030[0x48 - 0x30];
    Request_14107A8E0* pRequest;        // 0x48
    int nRequest;                       // 0x50
    Text_14107A8E0 tName;               // 0x58
    char pad068[0x130 - 0x68];
    Table_14107A8E0 tTable;             // 0x130
    char pad148[0x170 - 0x148];
    Text_14107A8E0 tText;               // 0x170
};

// 0x000000014107A8E0
void sub_000000014107A8E0(Session_14107A8E0* pSession, void*, int nValue)
{
    Owner_14107A8E0* pOwner = pSession->pOwner;
    pOwner->n118 = 0;
    pOwner->tWorker.Stop();
    sub_000000014107B820((Owner_14107B820*)pSession, nValue);
    Request_14107A8E0* pRequest = pSession->pRequest;
    pSession->pRequest = 0;
    if (pRequest)
        pRequest->Destroy(1);
    pSession->nRequest = -1;
    pSession->tName.Clear();
    pSession->tTable.Clear();
    pSession->tText.Clear();
}
