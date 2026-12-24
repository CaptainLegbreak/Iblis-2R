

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
typedef void* (*AllocFn_14086BDD0)(IAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_14086BDD0 { void* pSlot0; AllocFn_14086BDD0 pfnAlloc; };
IAllocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_0000000141E3F448;   // 0x0000000141E3F448
extern IAllocator* g_0000000141E3F510;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_0000000141E3F510)
    {
        g_0000000141E3F448.pVtbl = g_000000014169B820;
        g_0000000141E3F510 = reinterpret_cast<IAllocator*>(&g_0000000141E3F448);
    }
    return g_0000000141E3F510;
}

struct StaticLock_14086BDD0
{
    StaticLock_14086BDD0() { InitializeSRWLock(&tLock); }
    ~StaticLock_14086BDD0() {}
    _RTL_SRWLOCK tLock;
};

inline _RTL_SRWLOCK* GetRecorderLock()
{
    static StaticLock_14086BDD0 s_tLock;
    return &s_tLock.tLock;
}

struct Result_14086BDD0
{
    void* pValue;
};

struct AllocatorDesc_14086BDD0
{
    AllocatorDesc_14086BDD0(unsigned long long nQueue, int nType) : nQueue(nQueue), nType(nType) {}
    unsigned long long nQueue;
    int nType;
};

struct ListDesc_14086BDD0
{
    ListDesc_14086BDD0(unsigned long long nQueue) : nQueue(nQueue) {}
    unsigned long long nQueue;
    int nFlags;
};

struct ICommandList_14086BDD0
{
    virtual void Reset(void* pAllocator);
};

struct CommandList_14086BDD0
{
    char unk0x00[0x20];
    ICommandList_14086BDD0 tList;           // 0x20
};

struct Device_14086BDD0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20();
    virtual Result_14086BDD0 CreateCommandList(const ListDesc_14086BDD0& tDesc, CommandList_14086BDD0** ppList);
    virtual void Slot22(); virtual void Slot23(); virtual void Slot24(); virtual void Slot25();
    virtual Result_14086BDD0 CreateCommandAllocator(const AllocatorDesc_14086BDD0& tDesc, void** ppAllocator);
    virtual void Slot27();
    virtual void ResetAllocator(void* pAllocator);
};
extern Device_14086BDD0* g_0000000141C1C470;   // 0x0000000141C1C470
extern unsigned int g_0000000141C1C7A0;   // 0x0000000141C1C7A0

struct Renderer_14086BDD0;

struct Recorder_14086BDD0
{
    void* pAllocator;                       // 0x00
    CommandList_14086BDD0* pList;           // 0x08

    inline Recorder_14086BDD0(Renderer_14086BDD0* pRenderer);
};

class sub_0000000140772850
{
public:
    sub_0000000140772850();   // 0x0000000140772850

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

struct Object_1409A1FF0
{
    void* pLock;                            // 0x00
    void* p08;                              // 0x08
    char unk0x10[0x5C - 0x10];
    int n5C;                                // 0x5C
    int n60;                                // 0x60
    int n64;                                // 0x64

    Object_1409A1FF0();   // 0x00000001409A1FF0
    ~Object_1409A1FF0();  // 0x00000001409A2070
    // iblis: differs the destructor's unit names the class Object_1409A2070
};

struct RecorderSlots_14086BDD0
{
    Recorder_14086BDD0* apRecorders[3];

    RecorderSlots_14086BDD0() : apRecorders()
    {
        new (apRecorders) sub_0000000140772850[3];
    }
};

struct ThreadContext_14086BDD0
{
    RecorderSlots_14086BDD0 tSlots;         // 0x00
    Object_1409A1FF0 tObject;               // 0x18
    Object_1409A1FF0* pObject;              // 0x80
    void* p88;                              // 0x88
    bool bReady;                            // 0x90

    ThreadContext_14086BDD0() : pObject(0), p88(0), bReady(false) {}
};

inline void CopyRange(ThreadContext_14086BDD0* const* pFirst, ThreadContext_14086BDD0* const* pLast, ThreadContext_14086BDD0** pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
}

struct ContextArray_14086BDD0
{
    ThreadContext_14086BDD0** pData;        // 0x00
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
            IAllocator* pAllocator = sub_0000000140B3AC60();
            AllocFn_14086BDD0 pfnAlloc = (*(AllocatorVtbl_14086BDD0**)pAllocator)->pfnAlloc;
            ThreadContext_14086BDD0** pNew = (ThreadContext_14086BDD0**)pfnAlloc(pAllocator, nNew * sizeof(ThreadContext_14086BDD0*), 0x10);
            CopyRange(pData, pData + nSize, pNew);
            if (!bInline)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            bInline = 0;
            pData = pNew;
        }
    }

    void PushBack(ThreadContext_14086BDD0* const& pValue)
    {
        unsigned long long nIndex = &pValue - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        ThreadContext_14086BDD0** pSlot = &pData[nSize];
        if (nIndex < nSize)
            *pSlot = pData[nIndex];
        else
            *pSlot = pValue;
        ++nSize;
    }
};

struct ContextLock_14086BDD0
{
    ThreadContext_14086BDD0* pContext;
    _RTL_SRWLOCK* pLock;
    bool bLocked;
    ~ContextLock_14086BDD0();
};

struct Renderer_14086BDD0
{
    char unk0x0000[0x10];
    Device_14086BDD0* pDevice;              // 0x10
    char unk0x0018[0x58 - 0x18];
    unsigned long long nQueue;              // 0x58
    char unk0x0060[0x1408 - 0x60];
    _RTL_SRWLOCK tContextsLock;             // 0x1408
    ContextArray_14086BDD0 tContexts;       // 0x1410
    ThreadContext_14086BDD0* aInline[8];    // 0x1428
    _RTL_SRWLOCK tUseLock;                  // 0x1468

};

Recorder_14086BDD0::Recorder_14086BDD0(Renderer_14086BDD0* pRenderer)
    : pAllocator(0), pList(0)
{
    pRenderer->pDevice->CreateCommandAllocator(AllocatorDesc_14086BDD0(pRenderer->nQueue, 2), &pAllocator);
    pRenderer->pDevice->ResetAllocator(pAllocator);
    pRenderer->pDevice->CreateCommandList(ListDesc_14086BDD0(pRenderer->nQueue), &pList);
}

// Returns this thread's recording context, built and registered with the renderer the first time the thread asks,
// holding the renderer's shared lock.
// 0x000000014086BDD0
ContextLock_14086BDD0* sub_000000014086BDD0(Renderer_14086BDD0* pRenderer, ContextLock_14086BDD0* pResult)
{
    static thread_local ThreadContext_14086BDD0 s_tContext;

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
            Recorder_14086BDD0* pRecorder = static_cast<Recorder_14086BDD0*>(GetAllocator()->Allocate(sizeof(Recorder_14086BDD0), 0x10));
            if (pRecorder)
                new (static_cast<void*>(pRecorder)) Recorder_14086BDD0(pRenderer);
            s_tContext.tSlots.apRecorders[i] = pRecorder;
            ReleaseSRWLockExclusive(pLock);
        }

        AcquireSRWLockExclusive(&pRenderer->tContextsLock);
        Recorder_14086BDD0* pRecorder = s_tContext.tSlots.apRecorders[g_0000000141C1C7A0];
        g_0000000141C1C470->ResetAllocator(pRecorder->pAllocator);
        pRecorder->pList->tList.Reset(pRecorder->pAllocator);
        ThreadContext_14086BDD0* pContext = &s_tContext;
        pRenderer->tContexts.PushBack(pContext);
        ReleaseSRWLockExclusive(&pRenderer->tContextsLock);
    }

    AcquireSRWLockShared(&pRenderer->tUseLock);
    pResult->pContext = &s_tContext;
    pResult->pLock = &pRenderer->tUseLock;
    pResult->bLocked = true;
    return pResult;
}
