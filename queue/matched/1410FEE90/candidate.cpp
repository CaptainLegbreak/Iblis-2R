// 0x00000001410FEE90  reset the session state: stop the owner's worker, apply nValue, drop the current request and
// its name, free every node of the hash table and clear the last text
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_1411018B0
{
    Object_1411018B0* pNext;            // 0x00
};
Object_1411018B0* sub_00000001411018B0(Object_1411018B0* p);   // 0x00000001411018B0
struct Owner_1410FFDD0;
void sub_00000001410FFDD0(Owner_1410FFDD0* pOwner, int nReason);   // 0x00000001410FFDD0

struct Worker_1410FEE90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Stop();
};
struct Owner_1410FEE90
{
    char pad000[0xC0];
    Worker_1410FEE90 tWorker;           // 0xC0
    char pad0C8[0x118 - 0xC8];
    int n118;                           // 0x118
};
struct Request_1410FEE90
{
    virtual void Destroy(int bFree);
};
struct Text_1410FEE90
{
    char* pData;
    unsigned long long nSize;
    void Clear() { *pData = 0; nSize = 0; }
};
struct Table_1410FEE90
{
    unsigned long long nBuckets;        // 0x00
    Object_1411018B0** pBuckets;        // 0x08
    unsigned long long nNodes;          // 0x10

    void Clear()
    {
        if (pBuckets)
        {
            for (unsigned long long i = 0; i < nBuckets; ++i)
            {
                Object_1411018B0* pNode = pBuckets[i];
                while (pNode)
                {
                    Object_1411018B0* pNext = pNode->pNext;
                    sub_00000001411018B0(pNode);
                    sub_0000000140BB4BD0()->Free(pNode);
                    pNode = pNext;
                }
                pBuckets[i] = 0;
            }
        }
        nNodes = 0;
    }
};

struct Session_1410FEE90
{
    char pad000[0x28];
    Owner_1410FEE90* pOwner;            // 0x28
    char pad030[0x48 - 0x30];
    Request_1410FEE90* pRequest;        // 0x48
    int nRequest;                       // 0x50
    Text_1410FEE90 tName;               // 0x58
    char pad068[0x130 - 0x68];
    Table_1410FEE90 tTable;             // 0x130
    char pad148[0x170 - 0x148];
    Text_1410FEE90 tText;               // 0x170
};

// 0x00000001410FEE90
void sub_00000001410FEE90(Session_1410FEE90* pSession, void*, int nValue)
{
    Owner_1410FEE90* pOwner = pSession->pOwner;
    pOwner->n118 = 0;
    pOwner->tWorker.Stop();
    sub_00000001410FFDD0((Owner_1410FFDD0*)pSession, nValue);
    Request_1410FEE90* pRequest = pSession->pRequest;
    pSession->pRequest = 0;
    if (pRequest)
        pRequest->Destroy(1);
    pSession->nRequest = -1;
    pSession->tName.Clear();
    pSession->tTable.Clear();
    pSession->tText.Clear();
}
