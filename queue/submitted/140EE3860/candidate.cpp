typedef void (*Free_00000001407ECC80)(void* pMemory, int nFlags);
extern Free_00000001407ECC80 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Shared_140EE3860
{
    virtual void Slot0();
    virtual void Destroy();
    long volatile nRefs;
};

inline void Release_140EE3860(Shared_140EE3860* pShared)
{
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        pShared->Destroy();
}

inline void Free_140EE3860(void*& pMemory)
{
    if (pMemory)
    {
        if (g_0000000141DE7278)
            g_0000000141DE7278(pMemory, 0);
        else
            sub_00000001407E3030(pMemory, 0);
        pMemory = nullptr;
    }
}

struct Buffer_140EE3860
{
    void* pData;

    ~Buffer_140EE3860()
    {
        Free_140EE3860(pData);
    }
};

struct SharedRef_140EE3860
{
    Shared_140EE3860* pShared;

    ~SharedRef_140EE3860()
    {
        Release_140EE3860(pShared);
    }
};

struct Event_140EE3860
{
    void* hHandle;

    ~Event_140EE3860()
    {
        CloseHandle(hHandle);
    }
};

// A smaller loader state: four buffers, a shared reference and an event, destroyed in reverse order.
struct Loader_140EE3860
{
    Buffer_140EE3860 tBuffer00;     // 0x00
    char pad08[0x10];
    Buffer_140EE3860 tBuffer18;     // 0x18
    char pad20[0x30];
    Buffer_140EE3860 tBuffer50;     // 0x50
    char pad58[0x10];
    Buffer_140EE3860 tBuffer68;     // 0x68
    char pad70[0x8];
    SharedRef_140EE3860 tShared78;  // 0x78
    Event_140EE3860 tEvent;         // 0x80

    ~Loader_140EE3860();
};

// 0x0000000140EE3860
Loader_140EE3860::~Loader_140EE3860()
{
}
