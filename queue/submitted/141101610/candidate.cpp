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
// The callback handed over: it only holds the owner.
struct Owner_1410FFDD0;
struct Kept_141101610
{
    Owner_1410FFDD0* pOwner;                        // 0x00
};
struct KeptImpl_141101610 : FunctionImplBase, Kept_141101610
{
    KeptImpl_141101610(Kept_141101610&& t) : Kept_141101610(static_cast<Kept_141101610&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x000000014005F330
    void Invoke() override;   // 0x0000000141101DE0
    void GetTypeInfo() override;   // 0x000000014006C750
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000141101DC0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000141101DC0
    void* GetCallable() override;   // 0x000000014005F300
};

struct String_140035890;
void sub_000000014005CEC0(String_140035890* pString, unsigned long long nLength);   // 0x000000014005CEC0
struct Param2_140069E00 { unsigned long long value; };
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nCount);   // 0x0000000140069E00
String_140035890* sub_000000014005F070(String_140035890* pString, unsigned long long nAt, const char* pText, unsigned long long nCount);   // 0x000000014005F070
extern const char g_0000000141722C70[];   // 0x0000000141722C70

// A string with room for 16 characters of its own.
struct Locale_141101610
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[17];                               // 0x18

    __forceinline Locale_141101610() : pData(aBuffer), nSize(0), nCapacity(16), bNotOwned(1)
    {
        aBuffer[0] = 0;
        sub_000000014005CEC0((String_140035890*)this, 0);
        pData[0] = 0;
        nSize = 0;
    }
    __forceinline ~Locale_141101610()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};
struct Entry_141101610
{
    char aUnknown00[0x28];
};
struct Region_141101610
{
    char aUnknown00[0x30];
    char tKey[0x28];                                // 0x30
    Entry_141101610* pEntries;                       // 0x58
    unsigned long long nEntries;                    // 0x60
};
struct Name_141101610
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
    char unk0x00[0x30];
    void* pTarget;                                  // 0x30
    char unk0x38[0x10];
    Listener_1410FFDD0* pListener;                  // 0x48
    int nId;                                        // 0x50
    char unk0x54[0x80 - 0x54];
    Region_141101610* pRegion;                       // 0x80
    unsigned long long nNext;                       // 0x88
    char unk0x90[0x198 - 0x90];
    Name_141101610 tName;                            // 0x198

    __forceinline void SetState(int nTo)
    {
        if (pListener != nullptr)
        {
            pListener->SetState(nId, nTo);
            nId = nTo;
        }
    }

    void sub_0000000141101610(bool bFirst);
};

// Starts the login with the listener (state 5), giving it the locale with a separator after the language.
// 0x0000000141101610
void Owner_1410FFDD0::sub_0000000141101610(bool bFirst)
{
    SetState(5);
    Locale_141101610 tLocale;
    sub_000000014005CEC0((String_140035890*)&tLocale, 5);
    sub_0000000140069E00((String_140035890*)&tLocale, tName.pData, Param2_140069E00{ tName.nSize });
    if (tLocale.nSize >= 4)
        sub_000000014005F070((String_140035890*)&tLocale, 2, g_0000000141722C70, 1);
    pListener->LogIn((char*)this + 0x58, bFirst, &tLocale, Function_14008F8C0((KeptImpl_141101610*)nullptr, Kept_141101610{ this }));
}
