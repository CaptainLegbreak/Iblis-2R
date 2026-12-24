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
// The callback of another signature: a type of its own, with the same code.
struct Tagged2_14005EF70;
void sub_000000014005EF70(Tagged2_14005EF70* pTagged);   // 0x000000014005EF70
// iblis: differs the instance for the other signature, folded with the first by the linker
struct Function2_14007FF80
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    FunctionImplBase* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
    Function2_14007FF80(const Function2_14007FF80& tOther) : nValue(1)
    {
        sub_000000014007FF80(&nValue, &tOther.nValue);
    }
    Function2_14007FF80(Function2_14007FF80&& tOther)
    {
        sub_00000001400660D0(&nValue, &tOther.nValue);
    }
    template <class Impl, class Callable>
    Function2_14007FF80(Impl*, Callable&& tCallable) : nValue(1)
    {
        void* pWhere = (sizeof(Impl) <= 0x28 && alignof(Impl) <= 8) ? (void*)this : AllocPayload_14007FF80(sizeof(Impl));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        ::new (pWhere) Impl(static_cast<Callable&&>(tCallable));
    }
    ~Function2_14007FF80()
    {
        FunctionImplBase* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged2_14005EF70*)this);
        }
    }
};

void sub_000000014107B280(void* pContext);   // 0x000000014107B280

struct Owner_14107B820;
typedef void (*Handler_14107AF30T)(void*);
// The placeholders of the callback's arguments and the owner, in the order std::tuple stores them.
struct BoundArgs_14107AF30
{
    struct Placeholder {} tFirst;                   // 0x00
    Owner_14107B820* pOwner;                        // 0x08

    BoundArgs_14107AF30(Owner_14107B820* p) : pOwner(p) {}
};
struct BoundCallback_14107AF30
{
    Handler_14107AF30T pfnHandler;                        // 0x00
    BoundArgs_14107AF30 tArgs;                       // 0x08

    BoundCallback_14107AF30(Handler_14107AF30T pfn, Owner_14107B820* p) : pfnHandler(pfn), tArgs(p) {}
    BoundCallback_14107AF30(BoundCallback_14107AF30&& t) : pfnHandler(t.pfnHandler), tArgs(t.tArgs) {}
};
struct CallbackImpl_14107AF30 : FunctionImplBase, BoundCallback_14107AF30
{
    CallbackImpl_14107AF30(BoundCallback_14107AF30&& t) : BoundCallback_14107AF30(static_cast<BoundCallback_14107AF30&&>(t)) {}
    void Invoke() override;   // 0x00000001400C5D10
    void GetTypeInfo() override;   // 0x00000001400C5CF0
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x00000001400C5CC0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001400C5CC0
    void* GetCallable() override;   // 0x000000014005F0E0
};

struct Owner_14107B820;
typedef void (*AnswerHandler_14107AF30T)(Owner_14107B820*, bool, const struct Answer_14107AF30&);
// The placeholders of the callback's arguments and the owner, in the order std::tuple stores them.
struct AnswerArgs_14107AF30
{
    struct Placeholder {} tFirst;                   // 0x00
    bool bRestart;                                  // 0x01
    Owner_14107B820* pOwner;                        // 0x08

    AnswerArgs_14107AF30(Owner_14107B820* p, bool b) : bRestart(b), pOwner(p) {}
};
struct BoundAnswer_14107AF30
{
    AnswerHandler_14107AF30T pfnHandler;                        // 0x00
    AnswerArgs_14107AF30 tArgs;                       // 0x08

    BoundAnswer_14107AF30(AnswerHandler_14107AF30T pfn, Owner_14107B820* p, bool b) : pfnHandler(pfn), tArgs(p, b) {}
    BoundAnswer_14107AF30(BoundAnswer_14107AF30&& t) : pfnHandler(t.pfnHandler), tArgs(t.tArgs) {}
};
struct AnswerImpl_14107AF30 : FunctionImplBase, BoundAnswer_14107AF30
{
    AnswerImpl_14107AF30(BoundAnswer_14107AF30&& t) : BoundAnswer_14107AF30(static_cast<BoundAnswer_14107AF30&&>(t)) {}
    void Invoke() override;   // 0x000000014107E0A0
    void GetTypeInfo() override;   // 0x00000001400C5CF0
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x000000014107E070
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x000000014107E070
    void* GetCallable() override;   // 0x000000014005F0E0
};

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
// The empty text.

struct Text_14107AF30
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                               // 0x18

    __forceinline Text_14107AF30(const char* szText, unsigned long long nLength) { sub_000000014005CDB0((String_1400357E0*)this, szText, nLength); }
    __forceinline ~Text_14107AF30()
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
void sub_00000001410BB2A0(void* pTarget, void* pRegion, void* pFirst, void* pSecond, const Text_14107AF30* pRequest, const Function_14007FF80* pCallback);   // 0x00000001410BB2A0
// iblis: differs the same object, seen through the types this unit names
struct Answer_14107AF30
{
    int nError;                                     // 0x00
    char aUnknown04[0x30 - 0x04];
    bool bToken;                                    // 0x30
    char aUnknown31[0x07];
    char tToken[0x28];                              // 0x38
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
    char unk0x00[0x30];
    void* pTarget;                                  // 0x30
    char unk0x38[0x10];
    Listener_14107B820* pListener;                  // 0x48
    int nId;                                        // 0x50

    // Sends an empty request with a callback that calls 0x14107B280 with the login.
    __forceinline void Send()
    {
        void* pTarget = this->pTarget;
        sub_00000001410BB2A0(pTarget, (char*)this + 0x58, (char*)pListener + 8, (char*)pListener + 0x30, &(const Text_14107AF30&)Text_14107AF30("", 0), &(const Function_14007FF80&)Function_14007FF80((CallbackImpl_14107AF30*)nullptr, BoundCallback_14107AF30(&sub_000000014107B280, this)));
    }

    void SetStateKnown(int nTo) { pListener->SetState(nId, nTo); nId = nTo; }

    __forceinline void SetState(int nTo)
    {
        if (pListener != nullptr)
        {
            pListener->SetState(nId, nTo);
            nId = nTo;
        }
    }
};
void sub_000000014107B0F0(Owner_14107B820* pOwner, bool bRestart, const Answer_14107AF30& tAnswer);   // 0x000000014107B0F0
// iblis: differs the same object, seen through the types this unit names
void sub_00000001410BCEE0(void* pTarget, const void* pToken, int nUnused, const Function2_14007FF80* pCallback);   // 0x00000001410BCEE0

// The answer to the login's start: goes on with the token when it has one, else sends an empty request; without a listener
// or on an error, ends the login with the error.
// 0x000000014107AF30
void sub_000000014107AF30(Owner_14107B820* pOwner, const Answer_14107AF30& tAnswer)
{
    int nError = tAnswer.nError;
    if (pOwner->pListener != nullptr && nError == 0)
    {
        if (tAnswer.bToken)
        {
            pOwner->SetStateKnown(2);
            sub_00000001410BCEE0(pOwner->pTarget, tAnswer.tToken, 0, &(const Function2_14007FF80&)Function2_14007FF80((AnswerImpl_14107AF30*)nullptr, BoundAnswer_14107AF30(&sub_000000014107B0F0, pOwner, false)));
        }
        else
        {
            pOwner->SetStateKnown(1);
            pOwner->Send();
        }
    }
    else
        sub_000000014107B820(pOwner, nError);
}
