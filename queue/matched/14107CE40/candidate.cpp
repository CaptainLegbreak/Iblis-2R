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

struct Owner_14107B820;
typedef void (*Handler_14107CE40T)(void*, const int*);
// The placeholders of the callback's arguments and the owner, in the order std::tuple stores them.
struct BoundArgs_14107CE40
{
    struct Placeholder {} tFirst;                   // 0x00
    Owner_14107B820* pOwner;                        // 0x08

    BoundArgs_14107CE40(Owner_14107B820* p) : pOwner(p) {}
};
struct BoundCallback_14107CE40
{
    Handler_14107CE40T pfnHandler;                        // 0x00
    BoundArgs_14107CE40 tArgs;                       // 0x08

    BoundCallback_14107CE40(Handler_14107CE40T pfn, Owner_14107B820* p) : pfnHandler(pfn), tArgs(p) {}
    BoundCallback_14107CE40(BoundCallback_14107CE40&& t) : pfnHandler(t.pfnHandler), tArgs(t.tArgs) {}
};
struct CallbackImpl_14107CE40 : FunctionImplBase, BoundCallback_14107CE40
{
    CallbackImpl_14107CE40(BoundCallback_14107CE40&& t) : BoundCallback_14107CE40(static_cast<BoundCallback_14107CE40&&>(t)) {}
    void Invoke() override;   // 0x00000001400C5D10
    void GetTypeInfo() override;   // 0x00000001400C5CF0
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x00000001400C5CC0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001400C5CC0
    void* GetCallable() override;   // 0x000000014005F0E0
};

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
// The empty text.

struct Text_14107CE40
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                               // 0x18

    __forceinline Text_14107CE40(const char* szText, unsigned long long nLength) { sub_000000014005CDB0((String_1400357E0*)this, szText, nLength); }
    __forceinline ~Text_14107CE40()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};
void sub_000000014107B820(Owner_14107B820* pOwner, int nReason);   // 0x000000014107B820
void sub_000000014107B810(void* pObject, const int* pValue);   // 0x000000014107B810
struct Param2_1400648B0 { unsigned long long value; };
String_1400357E0* sub_00000001400648B0(String_1400357E0* pString, const char* pText, Param2_1400648B0 nCount);   // 0x00000001400648B0
void sub_00000001410B7650(void* pRunner, const void* pName, const Function_14007FF80* pCallback, const Text_14107CE40* pText);   // 0x00000001410B7650
struct Name_14107CE40
{
    const char* pData;                              // 0x00
    unsigned long long nSize;                       // 0x08
};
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
    char unk0x00[0x28];
    void* pRunner;                                  // 0x28
    void* pTarget;                                  // 0x30
    char unk0x38[0x10];
    Listener_14107B820* pListener;                  // 0x48
    int nId;                                        // 0x50
    char unk0x54[0x170 - 0x54];
    char tName[0x28];                               // 0x170

    void sub_000000014107CE40(const Name_14107CE40& tText);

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
// 0x000000014107CE40
void Owner_14107B820::sub_000000014107CE40(const Name_14107CE40& tText)
{
    if (tText.nSize == 0)
    {
        sub_000000014107B820(this, 0x4B);
        return;
    }
    sub_00000001400648B0((String_1400357E0*)tName, tText.pData, Param2_1400648B0{ tText.nSize });
    SetState(9);
    void* pRunner = this->pRunner;
    sub_00000001410B7650(pRunner, tName, &(const Function_14007FF80&)Function_14007FF80((CallbackImpl_14107CE40*)nullptr, BoundCallback_14107CE40(&sub_000000014107B810, this)), &(const Text_14107CE40&)Text_14107CE40("", 0));
}
