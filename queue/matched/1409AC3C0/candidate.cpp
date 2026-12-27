extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* hEvent);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long nMilliseconds);

struct IUnknown_1409AC3C0
{
    virtual long QueryInterface(const void* pId, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};
struct IAllocator_1409AC3C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

// A doubly linked list; an empty one points to itself.
struct ListEntry_1409AC3C0
{
    ListEntry_1409AC3C0* pNext;                   // 0x00
    ListEntry_1409AC3C0* pPrev;                   // 0x08

    bool IsEmpty() const { return pNext == this; }
    void RemoveHead()
    {
        ListEntry_1409AC3C0* pHead = pNext;
        pHead->pPrev->pNext = pHead->pNext;
        pHead->pNext->pPrev = pHead->pPrev;
    }
};

// A D3D12 fence and the value it has reached.
struct Fence_1409AC3C0
{
    IUnknown_1409AC3C0* pFence;                   // 0x00
    char aUnknown08[8];
    ListEntry_1409AC3C0 tLink;                    // 0x10

    void Destroy()
    {
        if (pFence)
        {
            pFence->Release();
            pFence = nullptr;
        }
    }
};
struct SyncPoint_1409AC3C0
{
    char aUnknown00[0x10];
    ListEntry_1409AC3C0 tLink;                    // 0x10
};

// The set of resources that a job has to make resident
struct Set_1409AC3C0
{
    char aUnknown00[8];
    void* pItems;                           // 0x08
    char aUnknown10[0x18];
    IAllocator_1409AC3C0* pAllocator;             // 0x28

    ~Set_1409AC3C0() { pAllocator->Free(pItems); }
};
struct SetHolder_1409AC3C0
{
    Set_1409AC3C0* pSet;                          // 0x00
    char aUnknown08[8];
    IAllocator_1409AC3C0* pAllocator;             // 0x10

    ~SetHolder_1409AC3C0()
    {
        Set_1409AC3C0* pOld = pSet;
        IAllocator_1409AC3C0* pOwner = pAllocator;
        if (pOld)
        {
            pOld->~Set_1409AC3C0();
            pOwner->Free(pOld);
        }
        pSet = nullptr;
    }
};
struct Job_1409AC3C0
{
    char aUnknown00[8];
    SetHolder_1409AC3C0 tSet;                     // 0x08
};

// Deletes an array of jobs; its length is kept in front of it. Of a job, only the set has anything to destroy.
inline void DeleteArray_1409AC3C0(IAllocator_1409AC3C0* pAllocator, Job_1409AC3C0* p)
{
    if (p)
    {
        unsigned long long* pCount = (unsigned long long*)((char*)p - 8);
        const unsigned long long nCount = *pCount;
        for (unsigned long long i = 0; i < nCount; ++i)
            p[nCount - i - 1].tSet.~SetHolder_1409AC3C0();
        pAllocator->Free(pCount);
    }
}
template <class T> inline void Delete_1409AC3C0(IAllocator_1409AC3C0* pAllocator, T* p)
{
    pAllocator->Free(p);
}

inline void* InvalidHandle_1409AC3C0() { return (void*)-1; }

// Keeps the video memory within its budget: which resources are resident is decided on a thread of its own.
struct Residency_1409AC3C0
{
    unsigned long long nCapacity;           // 0x00
    Job_1409AC3C0* aJobs;                         // 0x08
    void* hWork;                            // 0x10
    void* hThread;                          // 0x18
    char aUnknown20[0x28];
    volatile bool bStop;                    // 0x48
    volatile unsigned long long nRead;      // 0x50
    volatile unsigned long long nWrite;     // 0x58
    ListEntry_1409AC3C0 tFences;                  // 0x60
    char aUnknown70[8];
    Fence_1409AC3C0 tThreadFence;                 // 0x78
    ListEntry_1409AC3C0 tSyncPoints;              // 0x98
    char aUnknownA8[8];
    void* hCompletion;                      // 0xB0
    void* hDone;                            // 0xB8
    IAllocator_1409AC3C0* pAllocator;             // 0xC0
    char aUnknownC8[8];
    IUnknown_1409AC3C0* pDevice;                  // 0xD0
    IUnknown_1409AC3C0* pAdapter;                 // 0xD8

    Job_1409AC3C0* Pop()
    {
        if (nRead == nWrite)
            return nullptr;
        const unsigned long long nIndex = nRead % nCapacity;
        Job_1409AC3C0* pJob = aJobs + nIndex;
        nRead = nRead + 1;
        return pJob;
    }
    void sub_00000001409AC3C0();
};

// Stops the thread and lets go of everything. The device and the adapter may already be gone, so a crash while they
// are released is ignored.
// 0x00000001409AC3C0
void Residency_1409AC3C0::sub_00000001409AC3C0()
{
    tThreadFence.Destroy();
    if (hCompletion != InvalidHandle_1409AC3C0())
    {
        CloseHandle(hCompletion);
        hCompletion = InvalidHandle_1409AC3C0();
    }
    Job_1409AC3C0* pJob = Pop();
    while (pJob)
        pJob = Pop();
    bStop = true;
    if (!SetEvent(hWork))
        GetLastError();
    if (hThread != InvalidHandle_1409AC3C0())
    {
        WaitForSingleObject(hThread, 0xFFFFFFFF);
        CloseHandle(hThread);
        hThread = InvalidHandle_1409AC3C0();
    }
    if (hWork != InvalidHandle_1409AC3C0())
    {
        CloseHandle(hWork);
        hWork = InvalidHandle_1409AC3C0();
    }
    if (hDone != InvalidHandle_1409AC3C0())
    {
        CloseHandle(hDone);
        hDone = InvalidHandle_1409AC3C0();
    }
    while (!tFences.IsEmpty())
    {
        Fence_1409AC3C0* pFence = (Fence_1409AC3C0*)((char*)tFences.pNext - 0x10);
        pFence->Destroy();
        tFences.RemoveHead();
        Delete_1409AC3C0(pAllocator, pFence);
    }
    if (pDevice)
    {
        __try
        {
            pDevice->Release();
        }
        __except (1)
        {
        }
        pDevice = nullptr;
    }
    if (pAdapter)
    {
        __try
        {
            pAdapter->Release();
        }
        __except (1)
        {
        }
        pAdapter = nullptr;
    }
    while (!tSyncPoints.IsEmpty())
    {
        SyncPoint_1409AC3C0* pPoint = (SyncPoint_1409AC3C0*)((char*)tSyncPoints.pNext - 0x10);
        tSyncPoints.RemoveHead();
        Delete_1409AC3C0(pAllocator, pPoint);
    }
    DeleteArray_1409AC3C0(pAllocator, aJobs);
    aJobs = nullptr;
}
