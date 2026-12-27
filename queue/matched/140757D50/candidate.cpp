// iblis: std:c++17
// Loads a JSON file through the resource system and hands its text to the parser; false when there is no file or no text in it.
#include <atomic>

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

// A loaded file: its state, text and size.
struct Resource_140757D50
{
    // Atomic in the image: the loader 0x14074A160 sets it with a locked compare-exchange (0x1407BA2CD), 0x14074B390 with an
    // exchange (0x1407BB298).
    std::atomic<int> nState;                // 0x00
    const char* pData;                      // 0x08
    unsigned long long nSize;               // 0x10
};

struct Handle_14057D210
{
    Resource_140757D50* pObject;            // 0x00
    RefCount_00000001407D5F40* pRefCount;   // 0x08

    __forceinline ~Handle_14057D210()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_00000001407D5F40* pCount = pRefCount;
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};

struct Object_140061370
{
    const char* pPath;                      // 0x00
    char unk0x08[0x110];

    ~Object_140061370();   // 0x0000000140061370
};

struct Loader_140749CE0
{
    Handle_14057D210 LoadResource(const Object_140061370& tRequest, int nMode);   // 0x000000014074A0B0
};
struct Registry_140749CE0;
Registry_140749CE0* sub_0000000140749CE0();   // 0x0000000140749CE0

struct Object_0000000140755B80;
bool sub_0000000140757E60(Object_0000000140755B80* pJson, const char* pData, unsigned long long nSize);   // 0x0000000140757E60
// iblis: differs its body's fourth parameter is only the home slot of a local; no caller sets r9

// 0x0000000140757D50
bool sub_0000000140757D50(Object_0000000140755B80* pJson, Object_140061370 tRequest)
{
    bool bResult = false;
    Handle_14057D210 tHandle = static_cast<Loader_140749CE0*>(((void*)sub_0000000140749CE0()))->LoadResource(tRequest, 0);
    const Resource_140757D50* const pResource = tHandle.pObject;
    if (pResource->nState.load(std::memory_order_acquire) == 3)
    {
        if (!pResource->nSize)
            return false;
        bResult = sub_0000000140757E60(pJson, pResource->pData, pResource->nSize);
    }
    return bResult;
}
