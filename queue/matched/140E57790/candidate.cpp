// Tears down a loader's state: closes its event, drops its two shared references and frees its eight buffers,
// in reverse order of declaration.
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Shared_140E57790
{
    virtual void Slot0();
    virtual void Destroy();
    long volatile nRefs;
};

inline void Release_140E57790(Shared_140E57790* pShared)
{
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        pShared->Destroy();
}

inline void Free_140E57790(void*& pMemory)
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

struct Buffer_140E57790
{
    void* pData;

    ~Buffer_140E57790()
    {
        Free_140E57790(pData);
    }
};

struct SharedRef_140E57790
{
    Shared_140E57790* pShared;

    ~SharedRef_140E57790()
    {
        Release_140E57790(pShared);
    }
};

struct Event_140E57790
{
    void* hHandle;

    ~Event_140E57790()
    {
        CloseHandle(hHandle);
    }
};

struct Loader_140E57790
{
    Buffer_140E57790 tBuffer00;     // 0x00
    char pad08[0x10];
    Buffer_140E57790 tBuffer18;     // 0x18
    char pad20[0x10];
    Buffer_140E57790 tBuffer30;     // 0x30
    char pad38[0x10];
    Buffer_140E57790 tBuffer48;     // 0x48
    char pad50[0x18];
    SharedRef_140E57790 tShared68;  // 0x68
    char pad70[0x10];
    Buffer_140E57790 tBuffer80;     // 0x80
    char pad88[0x8];
    Buffer_140E57790 tBuffer90;     // 0x90
    char pad98[0x8];
    Buffer_140E57790 tBufferA0;     // 0xA0
    char padA8[0x8];
    Buffer_140E57790 tBufferB0;     // 0xB0
    char padB8[0x8];
    SharedRef_140E57790 tSharedC0;  // 0xC0
    Event_140E57790 tEvent;         // 0xC8

    ~Loader_140E57790();
};

// 0x0000000140E57790
Loader_140E57790::~Loader_140E57790()
{
}
