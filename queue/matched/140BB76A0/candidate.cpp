// iblis: std:c++17
typedef unsigned long long size_t;
struct IAllocator_415AEB00;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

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

inline void* AllocPayload_14007E0E0(size_t nSize)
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

// The copy and the move of a blz::function.
struct Payload_1412F4B00
{
    unsigned long long aValue[5];
    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};
struct Payload_1410B91F0
{
    unsigned long long aValue[5];
    Payload_1410B91F0(const Payload_1410B91F0& other);   // 0x00000001400660D0
};

struct FunctionStorage
{
	unsigned long long aStorage[8];
};

// Slot 0 stands for the compiler's deleting destructor.
struct FunctionImplBase
{
	virtual void* sub_000000014007F240(unsigned int nFlags);   // 0x000000014005F160
	virtual void sub_0000000140C053A0() = 0;
	virtual void sub_000000014007E850() = 0;
	virtual FunctionImplBase* sub_0000000140C05320(FunctionStorage& tWhere) const = 0;
	virtual FunctionImplBase* sub_0000000140C05360(FunctionStorage& tWhere) = 0;
	virtual void* GetCallable() = 0;
};

extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C
// iblis: differs the compiler declares _purecall as int(); it is the pure-call slot marker only

// A type-erased callable: bit 0 set means the slot holds a heap pointer (1 alone is empty); clear means the object
// lives in the slot itself.
struct Function_14007E0E0
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    FunctionImplBase* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
    Function_14007E0E0(const Function_14007E0E0& tOther) { ::new ((void*)this) Payload_1412F4B00((const Payload_1412F4B00&)tOther); }
    Function_14007E0E0(Function_14007E0E0&& tOther) { ::new ((void*)this) Payload_1410B91F0((const Payload_1410B91F0&)tOther); }
    template <class Impl, class Callable>
    Function_14007E0E0(Impl*, Callable tCallable) : nValue(1)
    {
        void* pWhere = (sizeof(Impl) <= 0x28 && alignof(Impl) <= 8) ? (void*)this : AllocPayload_14007E0E0(sizeof(Impl));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        ::new (pWhere) Impl(static_cast<Callable&&>(tCallable));
    }
    ~Function_14007E0E0()
    {
        FunctionImplBase* pObject = Get();
        if (pObject)
        {
            pObject->sub_000000014007F240(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

extern "C" unsigned long long __cdecl strlen(const char* sz);
#pragma intrinsic(strlen)
struct String_1400357E0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;           // the top bit: the characters are in the local buffer
    char aBuffer[16];                           // 0x18

    __forceinline String_1400357E0() : nSize(0)
    {
        pData = aBuffer;
        nCapacity = 15;
        bNotOwned = 1;
        *pData = 0;
    }
    __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, pAllocation);
        }
    }
    static __forceinline unsigned long long Length(const char* sz)
    {
        return *sz ? strlen(sz) : 0;
    }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    __forceinline String_1400357E0& operator=(const char* sz) { return assign(sz, Length(sz)); }
};
struct sub_0000000140746EF0_Client
{
    char unk0x00[0x58];                                              // +0x00
    unsigned int (*pGetUser)();                                      // +0x58
    char unk0x60[0x20];                                              // +0x60
    void (*pRelease)(void* pObject);                                 // +0x80
    char unk0x88[0x8];                                               // +0x88
    void* (*pFindInterface)(void* pUser, const char* szVersion);     // +0x90
};
typedef sub_0000000140746EF0_Client* sub_0000000140746EF0_ClientPtr;
extern sub_0000000140746EF0_ClientPtr g_0000000141E51BB0;   // 0x0000000141E51BB0
extern char g_000000014189CDE8[];   // 0x000000014189CDE8
struct Context_1401203D0;
extern Context_1401203D0 g_000000014189CDF8;   // 0x000000014189CDF8
// The client's interface slot when a client is attached (its 0x80 entry hands back the slot for the key), else the
// built-in slot.
inline void** GetInterfaceSlot_14007F510()
{
    if (g_0000000141E51BB0)
        return ((void** (*)(void*))g_0000000141E51BB0->pRelease)(g_000000014189CDE8);
    return ((void**)&g_000000014189CDF8);
}
struct Account_140CC8870
{
    unsigned char bOnline : 1;              // 0x00
    char unk0x01[0xA7];
};
extern Account_140CC8870 g_0000000141D3AA00[4];   // 0x0000000141D3AA00
// iblis: differs the array has one record of 0xA8 bytes per player
extern int g_0000000141CF2414;   // 0x0000000141CF2414
struct Config_140BBBE80;
const char* sub_0000000140BBBE80(Config_140BBBE80* pConfig);   // 0x0000000140BBBE80
struct Registry_140B8B7B0
{
    char a00[0x508590];
    Config_140BBBE80* pSession;                  // 0x508590
};
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
void sub_00000001407483B0(void* pUnused, Function_14007E0E0* pJob);   // 0x00000001407483B0

struct Login_140BB76A0;
// The answer goes back to the request that asked.
struct Callable_140BB76A0
{
    Login_140BB76A0* pLogin;                    // +0x00
};
struct FunctionImpl_140BB76A0 : FunctionImplBase, Callable_140BB76A0   // vtable 0x00000001416A12B8
{
    __forceinline FunctionImpl_140BB76A0(Callable_140BB76A0&& tCallable) : Callable_140BB76A0(static_cast<Callable_140BB76A0&&>(tCallable)) {}
    void* sub_000000014007F240(unsigned int nFlags) override;   // 0x000000014005F110
    void sub_0000000140C053A0() override;   // 0x0000000140BB78C0
    void sub_000000014007E850() override;   // 0x0000000140066F60
    FunctionImplBase* sub_0000000140C05320(FunctionStorage& tWhere) const override;   // 0x0000000140BB78A0
    FunctionImplBase* sub_0000000140C05360(FunctionStorage& tWhere) override;   // 0x0000000140BB78A0
    void* GetCallable() override;   // 0x000000014005F0E0
};
// Asks the login server for a token.
struct Login_140BB76A0
{
    char a00[8];
    int nState;                                 // 0x08
    char a0c[0x1c];
    int nError;                                 // 0x28
    void* p30;                                  // 0x30
    void* p38;                                  // 0x38
    int nAnswer;                                // 0x40

    void Start();
};
// Starts the request when the client is there and the player is online. Reports what stopped it otherwise.
// 0x0000000140BB76A0
void Login_140BB76A0::Start()
{
    if (!*GetInterfaceSlot_14007F510())
    {
        nState = 1;
        return;
    }
    if (g_0000000141D3AA00[static_cast<unsigned int>(g_0000000141CF2414)].bOnline)
    {
        nState = 2;
        nAnswer = 2;
        String_1400357E0 sHost;
        if (Config_140BBBE80* const pSession = sub_0000000140B8B7B0()->pSession)
            sHost = sub_0000000140BBBE80(pSession);
        Function_14007E0E0 tJob((FunctionImpl_140BB76A0*)nullptr, Callable_140BB76A0{ this });
        sub_00000001407483B0(nullptr, &tJob);
    }
    else
    {
        p30 = nullptr;
        nError = 3;
        p38 = nullptr;
        nState = 4;
    }
}
