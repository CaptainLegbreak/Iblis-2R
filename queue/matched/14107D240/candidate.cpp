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
// The callback handed over: it only holds the owner.
struct Owner_14107B820;
struct Kept_14107D240
{
    Owner_14107B820* pOwner;                        // 0x00
};
struct KeptImpl_14107D240 : FunctionImplBase, Kept_14107D240
{
    KeptImpl_14107D240(Kept_14107D240&& t) : Kept_14107D240(static_cast<Kept_14107D240&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x000000014005F110
    void Invoke() override;   // 0x000000014107DA20
    void GetTypeInfo() override;   // 0x000000014006C750
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x000000014107DA00
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x000000014107DA00
    void* GetCallable() override;   // 0x000000014005F0E0
};

struct String_1400357E0;
struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
};
struct Param2_1400648B0 { unsigned long long value; };
String_1400357E0* sub_00000001400648B0(String_1400357E0* pString, const char* pText, Param2_1400648B0 nCount);   // 0x00000001400648B0
String_1400357E0* sub_000000014005EE20(String_1400357E0* pString, unsigned long long nAt, const char* pText, unsigned long long nCount);   // 0x000000014005EE20

// A string with room for 16 characters of its own.
struct Locale_14107D240
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[17];                               // 0x18

    __forceinline Locale_14107D240() : pData(aBuffer), nSize(0), nCapacity(16), bNotOwned(1)
    {
        aBuffer[0] = 0;
        ((String_1400357E0*)this)->reserve(0);
        pData[0] = 0;
        nSize = 0;
    }
    __forceinline ~Locale_14107D240()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};
struct Entry_14107D240
{
    char aUnknown00[0x28];
};
struct Region_14107D240
{
    char aUnknown00[0x30];
    char tKey[0x28];                                // 0x30
    Entry_14107D240* pEntries;                       // 0x58
    unsigned long long nEntries;                    // 0x60
};
struct Name_14107D240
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
    char unk0x00[0x30];
    void* pTarget;                                  // 0x30
    char unk0x38[0x10];
    Listener_14107B820* pListener;                  // 0x48
    int nId;                                        // 0x50
    char unk0x54[0x80 - 0x54];
    Region_14107D240* pRegion;                       // 0x80
    unsigned long long nNext;                       // 0x88
    char unk0x90[0x198 - 0x90];
    Name_14107D240 tName;                            // 0x198

    __forceinline void SetState(int nTo)
    {
        if (pListener != nullptr)
        {
            pListener->SetState(nId, nTo);
            nId = nTo;
        }
    }

    void sub_000000014107D240(bool bFirst);
};

// Starts the login with the listener (state 5), giving it the locale with a separator after the language.
// 0x000000014107D240
void Owner_14107B820::sub_000000014107D240(bool bFirst)
{
    SetState(5);
    Locale_14107D240 tLocale;
    ((String_1400357E0*)&tLocale)->reserve(5);
    sub_00000001400648B0((String_1400357E0*)&tLocale, tName.pData, Param2_1400648B0{ tName.nSize });
    if (tLocale.nSize >= 4)
        sub_000000014005EE20((String_1400357E0*)&tLocale, 2, "-", 1);
    pListener->LogIn((char*)this + 0x58, bFirst, &tLocale, Function_14007FF80((KeptImpl_14107D240*)nullptr, Kept_14107D240{ this }));
}
