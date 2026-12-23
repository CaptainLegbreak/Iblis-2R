#include <atomic>

// The game's shared_ptr control block.
struct RefCount_141326DC0
{
    virtual ~RefCount_141326DC0();
    virtual void Vf1();
    virtual void Destroy();                 // slot 2: destroys the object
    virtual void Delete();                  // slot 3: deletes this block
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C

    __forceinline bool AddRefLock()
    {
        int nCount = nUses.load(std::memory_order_relaxed);
        while (nCount != 0)
            if (nUses.compare_exchange_weak(nCount, nCount + 1))
                return true;
        return false;
    }
    __forceinline void ReleaseWeak()
    {
        if (nWeaks.fetch_sub(1) - 1 == 0)
            Delete();
    }
    __forceinline void Release()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            ReleaseWeak();
        }
    }
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit set: the text is in aBuffer
    char aBuffer[16];                       // 0x18

    __forceinline String(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0((String_140035890*)this, pText, nLength);
    }
    __forceinline String(String&& tOther)
    {
        if (!(tOther.nCapacity & 0x8000000000000000ull))
        {
            pData = tOther.pData;
            nSize = tOther.nSize;
            tOther.nSize = 0;
            nCapacity = tOther.nCapacity & 0x7FFFFFFFFFFFFFFFull;
            tOther.pData = tOther.aBuffer;
            tOther.nCapacity = 0x800000000000000Full;
            tOther.pData[0] = 0;
        }
        else
        {
            sub_000000014005CDA0((String_140035890*)this, tOther.pData, tOther.nSize);
        }
    }
    __forceinline ~String()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct VarBase;
struct StringView;
template <class T> struct SharedRef
{
    T* pObject;              // 0x00
    RefCount_141326DC0* pCount;             // 0x08

    __forceinline SharedRef() : pObject(nullptr), pCount(nullptr) {}
    __forceinline ~SharedRef() { if (pCount) pCount->Release(); }
    __forceinline void Swap(SharedRef& tOther)
    {
        T* pOldObject = pObject;
        RefCount_141326DC0* pOldCount = pCount;
        pObject = tOther.pObject;
        pCount = tOther.pCount;
        tOther.pObject = pOldObject;
        tOther.pCount = pOldCount;
    }
    __forceinline void Reset() { SharedRef().Swap(*this); }
};
struct Int_141326DC0 { int n; };
struct Request_141326DC0
{
    char unk000[8];
    char t008[0x28];                        // 0x008
    char t030[0x78];                        // 0x030
    Int_141326DC0 n0A8;                               // 0x0A8
    char unk0ac[0xF4];
    const char* pDefault;                   // 0x1A0
    unsigned long long nDefault;            // 0x1A8
};
struct Registry
{
    void Register(const StringView& tName, const String& tDescription, String tDefault, int nFlags, SharedRef<VarBase>& tResult);   // 0x0000000141323DD0
};

struct RequestPtr_141326DC0
{
    Request_141326DC0* pObject;             // 0x00
    RefCount_141326DC0* pCount;             // 0x08

    __forceinline Request_141326DC0* operator->() const { return pObject; }
    __forceinline Request_141326DC0& operator*() const { return *pObject; }
    __forceinline bool IsLast() const { return pCount && pCount->nUses.load(std::memory_order_relaxed) == 1; }
};

struct Task_141326DC0
{
    void* unk00;                          // 0x00
    RequestPtr_141326DC0 tRequest;          // 0x08
    SharedRef<VarBase>* ppResult;   // 0x18

    void Run(Registry* pRegistry);
};

// Registers the text setting that the request describes and stores it where the caller asked, unless nobody else
// still holds the request.
// 0x0000000141326DC0
void Task_141326DC0::Run(Registry* pRegistry)
{
    if (tRequest.IsLast())
        return;
    ppResult->Reset();
    String tText(tRequest->pDefault, tRequest->nDefault);
    int n = tRequest->n0A8.n;
    SharedRef<VarBase>* pResult = ppResult;
    pRegistry->Register(*(const StringView*)tRequest->t008, *(const String*)tRequest->t030, static_cast<String&&>(tText), n, *pResult);
}
