

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockShared(_RTL_SRWLOCK* pLock);

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
typedef void* (*AllocFn_1408DD2D0)(IAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_1408DD2D0 { void* pSlot0; AllocFn_1408DD2D0 pfnAlloc; };
IAllocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct StaticLock_1408DD2D0
{
    StaticLock_1408DD2D0() { InitializeSRWLock(&tLock); }
    ~StaticLock_1408DD2D0() {}
    _RTL_SRWLOCK tLock;
};

inline _RTL_SRWLOCK* GetRecorderLock()
{
    static StaticLock_1408DD2D0 s_tLock;
    return &s_tLock.tLock;
}

struct Result_1408DD2D0
{
    void* pValue;
};

struct AllocatorDesc_1408DD2D0
{
    AllocatorDesc_1408DD2D0(unsigned long long nQueue, int nType) : nQueue(nQueue), nType(nType) {}
    unsigned long long nQueue;
    int nType;
};

struct ListDesc_1408DD2D0
{
    ListDesc_1408DD2D0(unsigned long long nQueue) : nQueue(nQueue) {}
    unsigned long long nQueue;
    int nFlags;
};

struct ICommandList_1408DD2D0
{
    virtual void Reset(void* pAllocator);
};

struct CommandList_1408DD2D0
{
    char unk0x00[0x20];
    ICommandList_1408DD2D0 tList;           // 0x20
};

struct Device_1408DD2D0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20();
    virtual Result_1408DD2D0 CreateCommandList(const ListDesc_1408DD2D0& tDesc, CommandList_1408DD2D0** ppList);
    virtual void Slot22(); virtual void Slot23(); virtual void Slot24(); virtual void Slot25();
    virtual Result_1408DD2D0 CreateCommandAllocator(const AllocatorDesc_1408DD2D0& tDesc, void** ppAllocator);
    virtual void Slot27();
    virtual void ResetAllocator(void* pAllocator);
};
extern Device_1408DD2D0* g_0000000141D0B640;   // 0x0000000141D0B640
extern unsigned int g_0000000141D0B970;   // 0x0000000141D0B970

struct Renderer_1408DD2D0;

struct Recorder_1408DD2D0
{
    void* pAllocator;                       // 0x00
    CommandList_1408DD2D0* pList;           // 0x08

    inline Recorder_1408DD2D0(Renderer_1408DD2D0* pRenderer);
};

class sub_00000001407E3970
{
public:
    sub_00000001407E3970();   // 0x00000001407E3970

    long long m_nValue;                   // +0x00
};

inline void* operator new[](unsigned long long nSize, void* pWhere)
{
    return pWhere;
}

inline void* operator new(unsigned long long nSize, void* pWhere)
{
    return pWhere;
}

struct Object_140A14C00
{
    void* pLock;                            // 0x00
    void* p08;                              // 0x08
    char unk0x10[0x5C - 0x10];
    int n5C;                                // 0x5C
    int n60;                                // 0x60
    int n64;                                // 0x64

    Object_140A14C00();   // 0x0000000140A14C00
    ~Object_140A14C00();  // 0x0000000140A14C80
    // iblis: differs the destructor's unit names the class Object_140A14C80
};

struct RecorderSlots_1408DD2D0
{
    Recorder_1408DD2D0* apRecorders[3];

    RecorderSlots_1408DD2D0() : apRecorders()
    {
        new (apRecorders) sub_00000001407E3970[3];
    }
};

struct ThreadContext_1408DD2D0
{
    RecorderSlots_1408DD2D0 tSlots;         // 0x00
    Object_140A14C00 tObject;               // 0x18
    Object_140A14C00* pObject;              // 0x80
    void* p88;                              // 0x88
    bool bReady;                            // 0x90

    ThreadContext_1408DD2D0() : pObject(0), p88(0), bReady(false) {}
};

inline void CopyRange(ThreadContext_1408DD2D0* const* pFirst, ThreadContext_1408DD2D0* const* pLast, ThreadContext_1408DD2D0** pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
}

struct ContextArray_1408DD2D0
{
    ThreadContext_1408DD2D0** pData;        // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bInline : 1;

    void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = (nCapacity >> 1) + nCapacity;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            IAllocator* pAllocator = sub_0000000140BB4BD0();
            AllocFn_1408DD2D0 pfnAlloc = (*(AllocatorVtbl_1408DD2D0**)pAllocator)->pfnAlloc;
            ThreadContext_1408DD2D0** pNew = (ThreadContext_1408DD2D0**)pfnAlloc(pAllocator, nNew * sizeof(ThreadContext_1408DD2D0*), 0x10);
            CopyRange(pData, pData + nSize, pNew);
            if (!bInline)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            bInline = 0;
            pData = pNew;
        }
    }

    void PushBack(ThreadContext_1408DD2D0* const& pValue)
    {
        unsigned long long nIndex = &pValue - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        ThreadContext_1408DD2D0** pSlot = &pData[nSize];
        if (nIndex < nSize)
            *pSlot = pData[nIndex];
        else
            *pSlot = pValue;
        ++nSize;
    }
};

struct ContextLock_1408DD2D0
{
    ThreadContext_1408DD2D0* pContext;
    _RTL_SRWLOCK* pLock;
    bool bLocked;
    ~ContextLock_1408DD2D0();
};

struct Renderer_1408DD2D0
{
    char unk0x0000[0x10];
    Device_1408DD2D0* pDevice;              // 0x10
    char unk0x0018[0x58 - 0x18];
    unsigned long long nQueue;              // 0x58
    char unk0x0060[0x1408 - 0x60];
    _RTL_SRWLOCK tContextsLock;             // 0x1408
    ContextArray_1408DD2D0 tContexts;       // 0x1410
    ThreadContext_1408DD2D0* aInline[8];    // 0x1428
    _RTL_SRWLOCK tUseLock;                  // 0x1468

};

Recorder_1408DD2D0::Recorder_1408DD2D0(Renderer_1408DD2D0* pRenderer)
    : pAllocator(0), pList(0)
{
    pRenderer->pDevice->CreateCommandAllocator(AllocatorDesc_1408DD2D0(pRenderer->nQueue, 2), &pAllocator);
    pRenderer->pDevice->ResetAllocator(pAllocator);
    pRenderer->pDevice->CreateCommandList(ListDesc_1408DD2D0(pRenderer->nQueue), &pList);
}

// Returns this thread's recording context, built and registered with the renderer the first time the thread asks,
// holding the renderer's shared lock.
// 0x00000001408DD2D0
ContextLock_1408DD2D0* sub_00000001408DD2D0(Renderer_1408DD2D0* pRenderer, ContextLock_1408DD2D0* pResult)
{
    static thread_local ThreadContext_1408DD2D0 s_tContext;

    if (!s_tContext.bReady)
    {
        s_tContext.bReady = true;
        s_tContext.tObject.p08 = pRenderer->pDevice;
        s_tContext.tObject.n60 = 0x1800000;
        s_tContext.tObject.n5C = 3;
        s_tContext.pObject = &s_tContext.tObject;
        for (int i = 0; i < 3; ++i)
        {
            _RTL_SRWLOCK* pLock = GetRecorderLock();
            AcquireSRWLockExclusive(pLock);
            Recorder_1408DD2D0* pRecorder = static_cast<Recorder_1408DD2D0*>(GetAllocator()->Allocate(sizeof(Recorder_1408DD2D0), 0x10));
            if (pRecorder)
                new (static_cast<void*>(pRecorder)) Recorder_1408DD2D0(pRenderer);
            s_tContext.tSlots.apRecorders[i] = pRecorder;
            ReleaseSRWLockExclusive(pLock);
        }

        AcquireSRWLockExclusive(&pRenderer->tContextsLock);
        Recorder_1408DD2D0* pRecorder = s_tContext.tSlots.apRecorders[g_0000000141D0B970];
        g_0000000141D0B640->ResetAllocator(pRecorder->pAllocator);
        pRecorder->pList->tList.Reset(pRecorder->pAllocator);
        ThreadContext_1408DD2D0* pContext = &s_tContext;
        pRenderer->tContexts.PushBack(pContext);
        ReleaseSRWLockExclusive(&pRenderer->tContextsLock);
    }

    AcquireSRWLockShared(&pRenderer->tUseLock);
    pResult->pContext = &s_tContext;
    pResult->pLock = &pRenderer->tUseLock;
    pResult->bLocked = true;
    return pResult;
}
