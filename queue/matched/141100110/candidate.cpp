typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void* AllocPayload_14008F8C0(size_t nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, size_t, size_t) = (void* (*)(IAllocator_415AEB00*, size_t, size_t))pAllocator->pVtbl->pSlots[1];
    return pfnAlloc(pAllocator, nSize, 16);
}

struct _RTL_SRWLOCK { void* Ptr; };
struct _RTL_CONDITION_VARIABLE { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void WakeConditionVariable(_RTL_CONDITION_VARIABLE* pVariable);

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
unsigned long long* sub_000000014006B8F0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014006B8F0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

struct FunctionStorage
{
	unsigned long long aStorage[8];
};

// Slot 0 stands for the compiler's deleting destructor.
struct FunctionImplBase
{
	virtual void* Destroy(unsigned int nFlags);   // 0x000000014005F380
	virtual void Invoke() = 0;
	virtual void GetTypeInfo() = 0;
	virtual FunctionImplBase* CopyTo(FunctionStorage& tWhere) const = 0;
	virtual FunctionImplBase* MoveTo(FunctionStorage& tWhere) = 0;
	virtual void* GetCallable() = 0;
};

extern "C" int __cdecl _purecall();   // 0x000000014156F44C
// iblis: differs the compiler declares _purecall as int(); it is the pure-call slot marker only

// A type-erased callable: bit 0 set means the slot holds a heap pointer (1 alone is empty); clear means the object
// lives in the slot itself.
struct Function_14008F8C0
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    FunctionImplBase* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
    Function_14008F8C0(const Function_14008F8C0& tOther) : nValue(1)
    {
        sub_000000014008F8C0(&nValue, &tOther.nValue);
    }
    Function_14008F8C0(Function_14008F8C0&& tOther)
    {
        sub_000000014006B8F0(&nValue, &tOther.nValue);
    }
    template <class Impl, class Callable>
    Function_14008F8C0(Impl*, Callable&& tCallable) : nValue(1)
    {
        void* pWhere = (sizeof(Impl) <= 0x28 && alignof(Impl) <= 8) ? (void*)this : AllocPayload_14008F8C0(sizeof(Impl));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        ::new (pWhere) Impl(static_cast<Callable&&>(tCallable));
    }
    ~Function_14008F8C0()
    {
        FunctionImplBase* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
void sub_00000001410FF830(void* pContext);   // 0x00000001410FF830

struct Owner_1410FFDD0;
// The placeholders of the callback's arguments and the owner, in the order std::tuple stores them.
struct BoundArgs_141100110
{
    struct Placeholder {} tFirst;                   // 0x00
    Owner_1410FFDD0* pOwner;                        // 0x08

    BoundArgs_141100110(Owner_1410FFDD0* p) : pOwner(p) {}
};
struct BoundCallback_141100110
{
    void (*pfnHandler)(void*);                      // 0x00
    BoundArgs_141100110 tArgs;                       // 0x08

    BoundCallback_141100110(void (*pfn)(void*), Owner_1410FFDD0* p) : pfnHandler(pfn), tArgs(p) {}
    BoundCallback_141100110(BoundCallback_141100110&& t) : pfnHandler(t.pfnHandler), tArgs(t.tArgs) {}
};
struct CallbackImpl_141100110 : FunctionImplBase, BoundCallback_141100110
{
    CallbackImpl_141100110(BoundCallback_141100110&& t) : BoundCallback_141100110(static_cast<BoundCallback_141100110&&>(t)) {}
    void Invoke() override;   // 0x00000001400DD520
    void GetTypeInfo() override;   // 0x00000001400DD500
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x00000001400DD4D0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001400DD4D0
    void* GetCallable() override;   // 0x000000014005F300
};

struct Context_140145EC0
{
    void* pUser;
};
struct sub_00000001407B6C00_Client
{
    char aUnknown00[0x80];
    Context_140145EC0* (*pfnContextInit)(void* pContextData);   // 0x80
};
extern sub_00000001407B6C00_Client* g_0000000141F40E20;   // 0x0000000141F40E20
extern char g_000000014198BDE8[];   // 0x000000014198BDE8
extern Context_140145EC0 g_000000014198BDF8;   // 0x000000014198BDF8

// The Steam client's context, or an empty one without the client.
static __forceinline Context_140145EC0* GetContext()
{
    if (g_0000000141F40E20)
    {
        Context_140145EC0* (*pfnContextInit)(void* pContextData) = g_0000000141F40E20->pfnContextInit;
        return pfnContextInit(g_000000014198BDE8);
    }
    return &g_000000014198BDF8;
}

struct Entry_141100110
{
    char aUnknown00[0x28];
};
struct Region_141100110
{
    char aUnknown00[0x30];
    char tKey[0x28];                                // 0x30
    Entry_141100110* pEntries;                       // 0x58
    unsigned long long nEntries;                    // 0x60
};
struct Name_141100110
{
    const char* pData;                              // 0x00
    unsigned long long nSize;                       // 0x08
};
void sub_0000000141141ED0(void* pTarget, void* pKey, bool bFirst, const Function_14008F8C0* pCallback);   // 0x0000000141141ED0
struct Listener_1410FFDD0
{
    virtual void* Destroy(unsigned int nFlags);
    virtual void Slot1();
    virtual void Slot2();
    virtual void ShowLegalForms(const Function_14008F8C0& tCallback);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void LogIn(void* pRegion, bool bFirst, const void* pName, const Function_14008F8C0& tCallback);
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void SetState(int nFrom, int nTo);
    virtual void Slot12();
    virtual void LinkAccount(int nState);
};

struct Owner_1410FFDD0
{
    char unk0x00[0x30];
    void* pTarget;                                  // 0x30
    char unk0x38[0x10];
    Listener_1410FFDD0* pListener;                  // 0x48
    int nId;                                        // 0x50
    char unk0x54[0x80 - 0x54];
    Region_141100110* pRegion;                       // 0x80
    unsigned long long nNext;                       // 0x88
    char unk0x90[0x198 - 0x90];
    Name_141100110 tName;                            // 0x198

    __forceinline void SetState(int nTo)
    {
        if (pListener != nullptr)
        {
            pListener->SetState(nId, nTo);
            nId = nTo;
        }
    }

    void sub_0000000141101610(bool bFirst);   // 0x0000000141101610
    void sub_0000000141100360(unsigned int nId, const Entry_141100110& tEntry);   // 0x0000000141100360
    void sub_0000000141100110(bool bMore, unsigned int nId);
};

// Takes the region's next entry while there is one; after the last, starts the login: through Steam when its client runs,
// else with a request of its own.
// 0x0000000141100110
void Owner_1410FFDD0::sub_0000000141100110(bool bMore, unsigned int nId)
{
    if (pListener == nullptr)
        return;
    if (bMore)
    {
        Region_141100110* pRegion = this->pRegion;
        unsigned long long nAt = nNext;
        if (nAt < pRegion->nEntries)
        {
            nNext = nAt + 1;
            sub_0000000141100360(nId, pRegion->pEntries[nAt]);
            return;
        }
    }
    if (GetContext()->pUser == nullptr)
        sub_0000000141141ED0(pTarget, pRegion->tKey, bMore, &(const Function_14008F8C0&)Function_14008F8C0((CallbackImpl_141100110*)nullptr, BoundCallback_141100110(&sub_00000001410FF830, this)));
    else
        sub_0000000141101610(bMore);
}
