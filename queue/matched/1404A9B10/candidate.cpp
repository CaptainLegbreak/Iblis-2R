struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
    ~Buffer()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

// A ring of blocks of eight buffers.
struct BufferDeque_00000001404A9F70
{
    Buffer** ppBlocks;              // 0x00
    unsigned long long nBlockCount; // 0x08
    unsigned long long nOffset;     // 0x10
    unsigned long long nSize;       // 0x18
};

void sub_00000001404A9F70(BufferDeque_00000001404A9F70* pDeque);   // 0x00000001404A9F70
void sub_00000001404AA120(Buffer* pFrom, Buffer* pTo);   // 0x00000001404AA120

struct Range_1404A9B10
{
    char* pBegin;
    char* pEnd;

    Range_1404A9B10(char* p, unsigned long long n) : pBegin(p), pEnd(p + n) {}
};

struct Queue_1404A9B10
{
    char unk0x000[0x250];
    BufferDeque_00000001404A9F70 tPending;  // 0x250
    Buffer tCurrent;                        // 0x270
    bool bHasCurrent;                       // 0x288
    char unk0x289[0x28C - 0x289];
    int nState;                             // 0x28C
};

struct Reader_1404A9B10
{
    Queue_1404A9B10* pQueue;                // 0x00
    Range_1404A9B10* pOut;                  // 0x08
};

// Takes the next pending buffer as the current one (unless the queue is in state 1 or has none pending) and points the
// reader's range at its bytes.
// 0x00000001404A9B10
void sub_00000001404A9B10(Reader_1404A9B10* pReader)
{
    Queue_1404A9B10* pQueue = pReader->pQueue;
    pQueue->bHasCurrent = pQueue->nState != 1 && pQueue->tPending.nSize;
    if (pReader->pQueue->bHasCurrent)
    {
        BufferDeque_00000001404A9F70& tPending = pReader->pQueue->tPending;
        unsigned long long nBlock = (tPending.nOffset >> 3) & (tPending.nBlockCount - 1);
        sub_00000001404AA120(&tPending.ppBlocks[nBlock][tPending.nOffset & 7], &pReader->pQueue->tCurrent);
        sub_00000001404A9F70(&pReader->pQueue->tPending);
        *pReader->pOut = Range_1404A9B10((char*)pReader->pQueue->tCurrent.pData, pReader->pQueue->tCurrent.nCount);
    }
}
