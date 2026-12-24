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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void* AllocPayload_14007FF80(size_t nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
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
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
unsigned long long* sub_00000001400660D0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400660D0
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

struct FunctionStorage
{
	unsigned long long aStorage[8];
};

// Slot 0 stands for the compiler's deleting destructor.
struct FunctionImplBase
{
	virtual void* Destroy(unsigned int nFlags);   // 0x000000014005F160
	virtual void Invoke() = 0;
	virtual void GetTypeInfo() = 0;
	virtual FunctionImplBase* CopyTo(FunctionStorage& tWhere) const = 0;
	virtual FunctionImplBase* MoveTo(FunctionStorage& tWhere) = 0;
	virtual void* GetCallable() = 0;
};

extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C
// iblis: differs the compiler declares _purecall as int(); it is the pure-call slot marker only

// A type-erased callable: bit 0 set means the slot holds a heap pointer (1 alone is empty); clear means the object
// lives in the slot itself.
struct Function_14007FF80
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    FunctionImplBase* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
    Function_14007FF80(const Function_14007FF80& tOther) : nValue(1)
    {
        sub_000000014007FF80(&nValue, &tOther.nValue);
    }
    Function_14007FF80(Function_14007FF80&& tOther)
    {
        sub_00000001400660D0(&nValue, &tOther.nValue);
    }
    template <class Impl, class Callable>
    Function_14007FF80(Impl*, Callable&& tCallable) : nValue(1)
    {
        void* pWhere = (sizeof(Impl) <= 0x28 && alignof(Impl) <= 8) ? (void*)this : AllocPayload_14007FF80(sizeof(Impl));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        ::new (pWhere) Impl(static_cast<Callable&&>(tCallable));
    }
    ~Function_14007FF80()
    {
        FunctionImplBase* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
void sub_000000014107B280(void* pContext);   // 0x000000014107B280

struct Owner_14107B820;
// The placeholders of the callback's arguments and the owner, in the order std::tuple stores them.
struct BoundArgs_14107BD40
{
    struct Placeholder {} tFirst;                   // 0x00
    Owner_14107B820* pOwner;                        // 0x08

    BoundArgs_14107BD40(Owner_14107B820* p) : pOwner(p) {}
};
struct BoundCallback_14107BD40
{
    void (*pfnHandler)(void*);                      // 0x00
    BoundArgs_14107BD40 tArgs;                       // 0x08

    BoundCallback_14107BD40(void (*pfn)(void*), Owner_14107B820* p) : pfnHandler(pfn), tArgs(p) {}
    BoundCallback_14107BD40(BoundCallback_14107BD40&& t) : pfnHandler(t.pfnHandler), tArgs(t.tArgs) {}
};
struct CallbackImpl_14107BD40 : FunctionImplBase, BoundCallback_14107BD40
{
    CallbackImpl_14107BD40(BoundCallback_14107BD40&& t) : BoundCallback_14107BD40(static_cast<BoundCallback_14107BD40&&>(t)) {}
    void Invoke() override;   // 0x00000001400C5D10
    void GetTypeInfo() override;   // 0x00000001400C5CF0
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x00000001400C5CC0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001400C5CC0
    void* GetCallable() override;   // 0x000000014005F0E0
};

struct Context_1401203D0
{
    void* pUser;
};
struct sub_0000000140746EF0_Client
{
    char aUnknown00[0x80];
    Context_1401203D0* (*pfnContextInit)(void* pContextData);   // 0x80
};
extern sub_0000000140746EF0_Client* g_0000000141E51BB0;   // 0x0000000141E51BB0
extern char g_000000014189CDE8[];   // 0x000000014189CDE8
extern Context_1401203D0 g_000000014189CDF8;   // 0x000000014189CDF8

// The Steam client's context, or an empty one without the client.
static __forceinline Context_1401203D0* GetContext()
{
    if (g_0000000141E51BB0)
    {
        Context_1401203D0* (*pfnContextInit)(void* pContextData) = g_0000000141E51BB0->pfnContextInit;
        return pfnContextInit(g_000000014189CDE8);
    }
    return &g_000000014189CDF8;
}

struct Entry_14107BD40
{
    char aUnknown00[0x28];
};
struct Region_14107BD40
{
    char aUnknown00[0x30];
    char tKey[0x28];                                // 0x30
    Entry_14107BD40* pEntries;                       // 0x58
    unsigned long long nEntries;                    // 0x60
};
struct Name_14107BD40
{
    const char* pData;                              // 0x00
    unsigned long long nSize;                       // 0x08
};
void sub_00000001410BD890(void* pTarget, void* pKey, bool bFirst, const Function_14007FF80* pCallback);   // 0x00000001410BD890
struct Listener_14107B820
{
    virtual void* Destroy(unsigned int nFlags);
    virtual void Slot1();
    virtual void Slot2();
    virtual void ShowLegalForms(const Function_14007FF80& tCallback);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void LogIn(void* pRegion, bool bFirst, const void* pName, const Function_14007FF80& tCallback);
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void SetState(int nFrom, int nTo);
    virtual void Slot12();
    virtual void LinkAccount(int nState);
};

struct Owner_14107B820
{
    char unk0x00[0x30];
    void* pTarget;                                  // 0x30
    char unk0x38[0x10];
    Listener_14107B820* pListener;                  // 0x48
    int nId;                                        // 0x50
    char unk0x54[0x80 - 0x54];
    Region_14107BD40* pRegion;                       // 0x80
    unsigned long long nNext;                       // 0x88
    char unk0x90[0x198 - 0x90];
    Name_14107BD40 tName;                            // 0x198

    __forceinline void SetState(int nTo)
    {
        if (pListener != nullptr)
        {
            pListener->SetState(nId, nTo);
            nId = nTo;
        }
    }

    void sub_000000014107D240(bool bFirst);   // 0x000000014107D240
    void sub_000000014107BF90(unsigned int nId, const Entry_14107BD40& tEntry);   // 0x000000014107BF90
    void sub_000000014107BD40(bool bMore, unsigned int nId);
};

// Takes the region's next entry while there is one; after the last, starts the login: through Steam when its client runs,
// else with a request of its own.
// 0x000000014107BD40
void Owner_14107B820::sub_000000014107BD40(bool bMore, unsigned int nId)
{
    if (pListener == nullptr)
        return;
    if (bMore)
    {
        Region_14107BD40* pRegion = this->pRegion;
        unsigned long long nAt = nNext;
        if (nAt < pRegion->nEntries)
        {
            nNext = nAt + 1;
            sub_000000014107BF90(nId, pRegion->pEntries[nAt]);
            return;
        }
    }
    if (GetContext()->pUser == nullptr)
        sub_00000001410BD890(pTarget, pRegion->tKey, bMore, &(const Function_14007FF80&)Function_14007FF80((CallbackImpl_14107BD40*)nullptr, BoundCallback_14107BD40(&sub_000000014107B280, this)));
    else
        sub_000000014107D240(bMore);
}
