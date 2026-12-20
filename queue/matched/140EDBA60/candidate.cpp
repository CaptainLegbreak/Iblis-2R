// Tears down a loader's state: closes its event, drops its two shared references and frees its eight buffers,
// in reverse order of declaration.
typedef void (*Free_00000001407ECC80)(void* pMemory, int nFlags);
extern Free_00000001407ECC80 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Shared_140EDBA60
{
    virtual void Slot0();
    virtual void Destroy();
    long volatile nRefs;
};

inline void Release_140EDBA60(Shared_140EDBA60* pShared)
{
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        pShared->Destroy();
}

inline void Free_140EDBA60(void*& pMemory)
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

struct Buffer_140EDBA60
{
    void* pData;

    ~Buffer_140EDBA60()
    {
        Free_140EDBA60(pData);
    }
};

struct SharedRef_140EDBA60
{
    Shared_140EDBA60* pShared;

    ~SharedRef_140EDBA60()
    {
        Release_140EDBA60(pShared);
    }
};

struct Event_140EDBA60
{
    void* hHandle;

    ~Event_140EDBA60()
    {
        CloseHandle(hHandle);
    }
};

struct Loader_140EDBA60
{
    Buffer_140EDBA60 tBuffer00;     // 0x00
    char pad08[0x10];
    Buffer_140EDBA60 tBuffer18;     // 0x18
    char pad20[0x10];
    Buffer_140EDBA60 tBuffer30;     // 0x30
    char pad38[0x10];
    Buffer_140EDBA60 tBuffer48;     // 0x48
    char pad50[0x18];
    SharedRef_140EDBA60 tShared68;  // 0x68
    char pad70[0x10];
    Buffer_140EDBA60 tBuffer80;     // 0x80
    char pad88[0x8];
    Buffer_140EDBA60 tBuffer90;     // 0x90
    char pad98[0x8];
    Buffer_140EDBA60 tBufferA0;     // 0xA0
    char padA8[0x8];
    Buffer_140EDBA60 tBufferB0;     // 0xB0
    char padB8[0x8];
    SharedRef_140EDBA60 tSharedC0;  // 0xC0
    Event_140EDBA60 tEvent;         // 0xC8

    ~Loader_140EDBA60();
};

// 0x0000000140EDBA60
Loader_140EDBA60::~Loader_140EDBA60()
{
}
