// Creates a 0x30-byte record through the owner's allocator: a fresh id from a global counter, a counted reference to
// the source's object and the source's two values; then hands it to a callback with an empty result, which it returns.
#include <string.h>
#include <new>

extern "C" long _InterlockedIncrement(volatile long*);
#pragma intrinsic(_InterlockedIncrement)
extern volatile long g_0000000141D0B0CC;   // 0x0000000141D0B0CC

struct IAllocator_140A3E210
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};

struct IRefCounted_140A3E210
{
    virtual void Slot0();
    virtual void AddRef();
};

struct Inner_140A3E210
{
    void* p00;
    IRefCounted_140A3E210* pObject;   // 0x08
    void* p10;                        // 0x10
    void* p18;                        // 0x18
};

struct Source_140A3E210
{
    void* p00;
    Inner_140A3E210* pInner;          // 0x08
};

struct Record_140A3E210
{
    int nId;                          // 0x00
    IRefCounted_140A3E210* pObject;   // 0x08
    void* p10;                        // 0x10
    void* p18;                        // 0x18
    void* p20;                        // 0x20
    void* p28;                        // 0x28

    Record_140A3E210()
    {
        nId = _InterlockedIncrement(&g_0000000141D0B0CC);
        pObject = nullptr;
        p10 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
    }
};

struct Result_140A3E210
{
    short nCode;
    int nValue;

    Result_140A3E210() : nCode(0), nValue(0) {}
};

typedef void (*Callback_140A3E210)(Record_140A3E210* pRecord, Result_140A3E210 tResult, void* pUser);

struct Owner_140A3E210
{
    void* p00;
    void* p08;
    IAllocator_140A3E210* pAllocator;   // 0x10

    Result_140A3E210 sub_0000000140A3E210(const Source_140A3E210& tSource, Callback_140A3E210 pfnDone, void* pUser);
};

// 0x0000000140A3E210
Result_140A3E210 Owner_140A3E210::sub_0000000140A3E210(const Source_140A3E210& tSource, Callback_140A3E210 pfnDone,
                                                       void* pUser)
{
    void* pMemory = pAllocator->Allocate(0x30, 8);
    memset(pMemory, 0, 0x30);
    Record_140A3E210* pRecord = new (pMemory) Record_140A3E210;
    IRefCounted_140A3E210* pObject = tSource.pInner ? tSource.pInner->pObject : nullptr;
    if (pObject)
        pObject->AddRef();
    pRecord->pObject = pObject;
    if (tSource.pInner)
    {
        pRecord->p18 = tSource.pInner->p10;
        pRecord->p10 = tSource.pInner->p18;
    }
    Result_140A3E210 tResult;
    pfnDone(pRecord, tResult, pUser);
    return tResult;
}
