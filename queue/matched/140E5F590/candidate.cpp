typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Shared_140E5F590
{
    virtual void Slot0();
    virtual void Destroy();
    long volatile nRefs;
};

inline void Release_140E5F590(Shared_140E5F590* pShared)
{
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        pShared->Destroy();
}

inline void Free_140E5F590(void*& pMemory)
{
    if (pMemory)
    {
        if (g_0000000141CF8068)
            g_0000000141CF8068(pMemory, 0);
        else
            sub_0000000140771F10(pMemory, 0);
        pMemory = nullptr;
    }
}

struct Buffer_140E5F590
{
    void* pData;

    ~Buffer_140E5F590()
    {
        Free_140E5F590(pData);
    }
};

struct SharedRef_140E5F590
{
    Shared_140E5F590* pShared;

    ~SharedRef_140E5F590()
    {
        Release_140E5F590(pShared);
    }
};

struct Event_140E5F590
{
    void* hHandle;

    ~Event_140E5F590()
    {
        CloseHandle(hHandle);
    }
};

// A smaller loader state: four buffers, a shared reference and an event, destroyed in reverse order.
struct Loader_140E5F590
{
    Buffer_140E5F590 tBuffer00;     // 0x00
    char pad08[0x10];
    Buffer_140E5F590 tBuffer18;     // 0x18
    char pad20[0x30];
    Buffer_140E5F590 tBuffer50;     // 0x50
    char pad58[0x10];
    Buffer_140E5F590 tBuffer68;     // 0x68
    char pad70[0x8];
    SharedRef_140E5F590 tShared78;  // 0x78
    Event_140E5F590 tEvent;         // 0x80

    ~Loader_140E5F590();
};

// 0x0000000140E5F590
Loader_140E5F590::~Loader_140E5F590()
{
}
