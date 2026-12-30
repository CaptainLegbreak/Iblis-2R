// Looks up the service registered under a type key and, when it is ready, turns the request into a message and sends it with the callback:
// the name with the callback bound to it, wrapped in a blz::function.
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

// The same interface of a callback that takes arguments: a type of its own in the source (one signature per type), which the
// linker folded with the one above.
struct CallbackImplBase
{
	virtual void* Destroy(unsigned int nFlags);   // 0x000000014005F160
	virtual void Invoke() = 0;
	virtual void GetTypeInfo() = 0;
	virtual CallbackImplBase* CopyTo(FunctionStorage& tWhere) const = 0;
	virtual CallbackImplBase* MoveTo(FunctionStorage& tWhere) = 0;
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
    Function_14007FF80(Impl*, Callable tCallable) : nValue(1)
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

struct String_1400357E0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10  negative: pData isn't owned
    unsigned long long aBuffer[2];              // 0x18  0x10 characters

    String_1400357E0(const String_1400357E0& tOther);
    String_1400357E0(String_1400357E0&& tOther);   // 0x000000014005D040
    __forceinline ~String_1400357E0()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, p);
        }
    }
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
__forceinline String_1400357E0::String_1400357E0(const String_1400357E0& tOther) { sub_000000014005CDB0(this, tOther.pData, tOther.nSize); }


// What the job calls: the callback, given the name.
struct Named_140BDB170
{
    String_1400357E0 tName;                      // 0x00
    Function_14007FF80 tCallback;                // 0x28

    __forceinline Named_140BDB170(const String_1400357E0& s, Function_14007FF80&& f) : tName(s), tCallback(static_cast<Function_14007FF80&&>(f)) {}
    __forceinline Named_140BDB170(Named_140BDB170&& t) : tName(static_cast<String_1400357E0&&>(t.tName)), tCallback(static_cast<Function_14007FF80&&>(t.tCallback)) {}
    ~Named_140BDB170();   // 0x0000000140BC82C0
};

struct FunctionImpl_Named_140BDB170 : CallbackImplBase, Named_140BDB170
{
	FunctionImpl_Named_140BDB170(Named_140BDB170&& tCallable) : Named_140BDB170(static_cast<Named_140BDB170&&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;   // 0x0000000140BC8E60
	void Invoke() override;   // 0x0000000140BDB5F0
	void GetTypeInfo() override;   // 0x0000000140B95940
	CallbackImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000140BDB530
	CallbackImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000140BDB590
	void* GetCallable() override;   // 0x000000014005F0E0
};

extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
struct Message_00000001410F1350;
// The message that the request becomes; it starts empty.
struct Local_140BDB170
{
    void** pVtbl;                                   // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits[1];                       // 0x10
    int nCachedSize;                                // 0x14
    int f_18;                                       // 0x18

    __forceinline Local_140BDB170() : pVtbl(g_00000001416DE3E8), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = 0;
        memset(has_bits, 0, sizeof(has_bits));
    }
    __forceinline ~Local_140BDB170()
    {
        pVtbl = g_00000001416DE3E8;
        sub_0000000140A02FE0(&internal_metadata);
    }
    operator const Message_00000001410F1350&() const { return *(const Message_00000001410F1350*)this; }
};
struct Service_140BDB170
{
    void* pUnknown00;                            // 0x000
    void* pQueue;                                // 0x008
    char ab0010[0x2C8 - 0x10];
    bool bStarted;                               // 0x2C8
    bool bConnected;                             // 0x2C9
    bool bReady;                                 // 0x2CA

    __forceinline bool IsReady() const { return bStarted && bConnected && bReady; }
    void sub_0000000141091260(const Message_00000001410F1350& tMessage, const Function_14007FF80& tCallback);   // 0x0000000141091260
};

struct Node_140BDB170
{
    Node_140BDB170* pNext;                       // 0x00
    unsigned long long nKey;                     // 0x08
    Service_140BDB170* pService;                 // 0x10
};

struct Registry_140BDB170
{
    char ab0000[0x38];
    unsigned long long nBucketCount;             // 0x38
    Node_140BDB170** ppBuckets;                  // 0x40

    // The key is always registered, so the chain is walked without a check for its end.
    __forceinline Service_140BDB170* Get(const unsigned long long& nKey)
    {
        unsigned long long nHash = nKey;
        nHash ^= nHash >> 33;
        nHash *= 0xff51afd7ed558ccdull;
        nHash ^= nHash >> 33;
        nHash *= 0xc4ceb9fe1a85ec53ull;
        nHash ^= nHash >> 33;
        Node_140BDB170* pNode = ppBuckets[nHash & (nBucketCount - 1)];
        while (pNode)
        {
            if (nKey == pNode->nKey)
                return pNode->pService;
            pNode = pNode->pNext;
        }
        __assume(0);
    }
};

extern unsigned long long g_00000001418AFBF8;   // 0x00000001418AFBF8

struct Request_140BDB170
{
    String_1400357E0 tName;                      // 0x00
    String_1400357E0 tUnknown28;                 // 0x28
    unsigned long long nUnknown50;               // 0x50
    unsigned long long nCode;                    // 0x58
};

struct Client_140BDB170
{
    Registry_140BDB170* pRegistry;               // 0x00

    void sub_0000000140BDB170(const Request_140BDB170& tRequest, Function_14007FF80&& tCallback);
};

bool sub_0000000140BDA5F0(Client_140BDB170* pClient, const Request_140BDB170* pRequest, Local_140BDB170* pMessage);   // 0x0000000140BDA5F0
// iblis: differs the same record under this unit's own type name

// 0x0000000140BDB170
void Client_140BDB170::sub_0000000140BDB170(const Request_140BDB170& tRequest, Function_14007FF80&& tCallback)
{
    if (!pRegistry)
        return;
    Service_140BDB170* pService = pRegistry->Get(g_00000001418AFBF8);
    if (!pService->IsReady())
        return;
    Local_140BDB170 tMessage;
    if (!sub_0000000140BDA5F0(this, &tRequest, &tMessage))
        return;
    pService->sub_0000000141091260(tMessage, Function_14007FF80((FunctionImpl_Named_140BDB170*)nullptr, Named_140BDB170(tRequest.tName, static_cast<Function_14007FF80&&>(tCallback))));
}
