// Creates a 0x30-byte record through the owner's allocator: a fresh id from a global counter, a counted reference to
// the source's object and the source's two values; then hands it to a callback with an empty result, which it returns.
#include <string.h>
#include <new>

extern "C" long _InterlockedIncrement(volatile long*);
#pragma intrinsic(_InterlockedIncrement)
extern volatile long g_0000000141C1DD88;   // 0x0000000141C1DD88

struct IAllocator_1409CB520
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};

struct IRefCounted_1409CB520
{
    virtual void Slot0();
    virtual void AddRef();
};

struct Inner_1409CB520
{
    void* p00;
    IRefCounted_1409CB520* pObject;   // 0x08
    void* p10;                        // 0x10
    void* p18;                        // 0x18
};

struct Source_1409CB520
{
    void* p00;
    Inner_1409CB520* pInner;          // 0x08
};

struct Record_1409CB520
{
    int nId;                          // 0x00
    IRefCounted_1409CB520* pObject;   // 0x08
    void* p10;                        // 0x10
    void* p18;                        // 0x18
    void* p20;                        // 0x20
    void* p28;                        // 0x28

    Record_1409CB520()
    {
        nId = _InterlockedIncrement(&g_0000000141C1DD88);
        pObject = nullptr;
        p10 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
    }
};

struct Result_1409CB520
{
    short nCode;
    int nValue;

    Result_1409CB520() : nCode(0), nValue(0) {}
};

typedef void (*Callback_1409CB520)(Record_1409CB520* pRecord, Result_1409CB520 tResult, void* pUser);

struct Owner_1409CB520
{
    void* p00;
    void* p08;
    IAllocator_1409CB520* pAllocator;   // 0x10

    Result_1409CB520 sub_00000001409CB520(const Source_1409CB520& tSource, Callback_1409CB520 pfnDone, void* pUser);
};

// 0x00000001409CB520
Result_1409CB520 Owner_1409CB520::sub_00000001409CB520(const Source_1409CB520& tSource, Callback_1409CB520 pfnDone,
                                                       void* pUser)
{
    void* pMemory = pAllocator->Allocate(0x30, 8);
    memset(pMemory, 0, 0x30);
    Record_1409CB520* pRecord = new (pMemory) Record_1409CB520;
    IRefCounted_1409CB520* pObject = tSource.pInner ? tSource.pInner->pObject : nullptr;
    if (pObject)
        pObject->AddRef();
    pRecord->pObject = pObject;
    if (tSource.pInner)
    {
        pRecord->p18 = tSource.pInner->p10;
        pRecord->p10 = tSource.pInner->p18;
    }
    Result_1409CB520 tResult;
    pfnDone(pRecord, tResult, pUser);
    return tResult;
}
