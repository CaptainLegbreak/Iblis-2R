// iblis: std:c++17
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

struct Owner_1410FFDD0;
typedef void (*Handler_141101210T)(void*, const int*);
// The placeholders of the callback's arguments and the owner, in the order std::tuple stores them.
struct BoundArgs_141101210
{
    struct Placeholder {} tFirst;                   // 0x00
    Owner_1410FFDD0* pOwner;                        // 0x08

    BoundArgs_141101210(Owner_1410FFDD0* p) : pOwner(p) {}
};
struct BoundCallback_141101210
{
    Handler_141101210T pfnHandler;                        // 0x00
    BoundArgs_141101210 tArgs;                       // 0x08

    BoundCallback_141101210(Handler_141101210T pfn, Owner_1410FFDD0* p) : pfnHandler(pfn), tArgs(p) {}
    BoundCallback_141101210(BoundCallback_141101210&& t) : pfnHandler(t.pfnHandler), tArgs(t.tArgs) {}
};
struct CallbackImpl_141101210 : FunctionImplBase, BoundCallback_141101210
{
    CallbackImpl_141101210(BoundCallback_141101210&& t) : BoundCallback_141101210(static_cast<BoundCallback_141101210&&>(t)) {}
    void Invoke() override;   // 0x00000001400DD520
    void GetTypeInfo() override;   // 0x00000001400DD500
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x00000001400DD4D0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001400DD4D0
    void* GetCallable() override;   // 0x000000014005F300
};

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
// The empty text.
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct Text_141101210
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                               // 0x18

    __forceinline Text_141101210(const char* szText, unsigned long long nLength) { sub_000000014005CDA0((String_140035890*)this, szText, nLength); }
    __forceinline ~Text_141101210()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};
void sub_00000001410FFDD0(Owner_1410FFDD0* pOwner, int nReason);   // 0x00000001410FFDD0
void sub_00000001410FFDC0(void* pObject, const int* pValue);   // 0x00000001410FFDC0
struct Param2_140069E00 { unsigned long long value; };
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nCount);   // 0x0000000140069E00
void sub_000000014113BC90(void* pRunner, const void* pName, const Function_14008F8C0* pCallback, const Text_141101210* pText);   // 0x000000014113BC90
struct Name_141101210
{
    const char* pData;                              // 0x00
    unsigned long long nSize;                       // 0x08
};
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
    char unk0x00[0x28];
    void* pRunner;                                  // 0x28
    void* pTarget;                                  // 0x30
    char unk0x38[0x10];
    Listener_1410FFDD0* pListener;                  // 0x48
    int nId;                                        // 0x50
    char unk0x54[0x170 - 0x54];
    char tName[0x28];                               // 0x170

    void sub_0000000141101210(const Name_141101210& tText);

    __forceinline void SetState(int nTo)
    {
        if (pListener != nullptr)
        {
            pListener->SetState(nId, nTo);
            nId = nTo;
        }
    }
};

// Takes the name over and sends it (state 9); an empty name ends the login with reason 0x4B.
// 0x0000000141101210
void Owner_1410FFDD0::sub_0000000141101210(const Name_141101210& tText)
{
    if (tText.nSize == 0)
    {
        sub_00000001410FFDD0(this, 0x4B);
        return;
    }
    sub_0000000140069E00((String_140035890*)tName, tText.pData, Param2_140069E00{ tText.nSize });
    SetState(9);
    void* pRunner = this->pRunner;
    sub_000000014113BC90(pRunner, tName, &(const Function_14008F8C0&)Function_14008F8C0((CallbackImpl_141101210*)nullptr, BoundCallback_141101210(&sub_00000001410FFDC0, this)), &(const Text_141101210&)Text_141101210(g_00000001415F6C40, 0));
}
