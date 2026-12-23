// iblis: std:c++17
#include <atomic>
#include "D2R/Allocator.h"

// The shared pointer's control block.
struct RefCount
{
    virtual ~RefCount() {}                  // 0x00000001400784A0
    virtual int Slot1() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    std::atomic<long> nUses{ 1 };           // 0x08
    std::atomic<long> nWeaks{ 1 };          // 0x0C

    void Release()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            if (nWeaks.fetch_sub(1) - 1 == 0)
                DeleteThis();
        }
    }
};
template<class T> struct SharedPtr
{
    T* pObject = nullptr;                   // 0x00
    RefCount* pRep = nullptr;               // 0x08

    SharedPtr() {}
    SharedPtr(T* p, RefCount* pCount) : pObject(p), pRep(pCount) {}
    SharedPtr(SharedPtr&& tOther);          // never called: the result is built in place
    ~SharedPtr()
    {
        if (pRep)
            pRep->Release();
    }
    SharedPtr& operator=(SharedPtr&& tOther)
    {
        T* const p = tOther.pObject;
        RefCount* const pCount = tOther.pRep;
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
        pObject = p;
        RefCount* const pOld = pRep;
        pRep = pCount;
        if (pOld)
            pOld->Release();
        return *this;
    }
};

typedef void (*FinishFunction)(void* pContext);
struct ChangeFlags
{
    unsigned int nSet;                      // 0x00
    unsigned int nChanged;                  // 0x04
};
// What the sound engine keeps for one playing sound.
struct SoundEntry
{
    void* pHandle;                          // 0x00
    int nIndex;                             // 0x08
    int nCount;                             // 0x0C
    unsigned long long n10;                 // 0x10
    float f18;                              // 0x18
    float f1C;                              // 0x1C
    float f20;                              // 0x20
    int n24;                                // 0x24
    char unk0x28[4];
    int n2C;                                // 0x2C
    int nLoopStart;                         // 0x30
    int nLoopEnd;                           // 0x34
    int nStartUnit;                         // 0x38
    int nEndUnit;                           // 0x3C
    int n40;                                // 0x40
    float f44;                              // 0x44
    float f48;                              // 0x48
    float f4C;                              // 0x4C
    float f50;                              // 0x50
    float f54;                              // 0x54
    float f58;                              // 0x58
    float f5C;                              // 0x5C
    float f60;                              // 0x60
    int n64;                                // 0x64
    float f68;                              // 0x68
    SharedPtr<void> tShared;                // 0x70
    float aLevels[8];                       // 0x80
    bool bA0 = false;                       // 0xA0
    ChangeFlags tFlags = {};                // 0xA4
    void* pB0;                              // 0xB0
    void* pB8;                              // 0xB8
    void* pC0;                              // 0xC0
    void* pC8;                              // 0xC8
    FinishFunction pfnFinish;               // 0xD0
    void* pFinishContext;                   // 0xD8

    SoundEntry()
    {
        Reset();
    }
    void Reset()
    {
        pHandle = nullptr;
        nIndex = -1;
        nCount = 0;
        f18 = 1.0f;
        f1C = 0.5f;
        f20 = 1.0f;
        n24 = 0;
        n2C = 0;
        nLoopStart = 0;
        nLoopEnd = 0;
        nStartUnit = 1;
        nEndUnit = 1;
        n40 = 0;
        n64 = 0;
        f68 = 1.0f;
        f44 = 0.0f;
        f48 = 0.0f;
        f4C = 0.0f;
        f50 = 0.0f;
        f54 = 0.0f;
        f58 = 0.0f;
        for (int i = 0; i < 8; ++i)
            aLevels[i] = 1.0f;
        f5C = 0.0f;
        f60 = 0.0f;
        tShared = SharedPtr<void>();
        n10 = 1;
        pB0 = nullptr;
        pB8 = nullptr;
        pC0 = nullptr;
        pC8 = nullptr;
        pfnFinish = nullptr;
        pFinishContext = nullptr;
    }
};
struct SoundEntryCount : RefCount
{
    // The object's memory; Destroy ends it, not the block's own destructor.
    union Storage
    {
        SoundEntry tEntry;

        Storage() : tEntry() {}
        ~Storage() {}
    } tStorage;                             // 0x10

    SoundEntryCount() {}
    int Slot1() override;                   // 0x0000000140087430
    void Destroy() override;                // 0x0000000140D5F810
    void DeleteThis() override;             // 0x0000000140087400
};

// Makes a sound entry and its use count in one block.
// 0x0000000140D5F3C0
SharedPtr<SoundEntry> sub_0000000140D5F3C0()
{
    SoundEntryCount* const pCount = new SoundEntryCount();
    return SharedPtr<SoundEntry>(&pCount->tStorage.tEntry, pCount);
}
