extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);

// std::shared_ptr control block.
struct RefCount_1407C71E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
    __forceinline bool AddRefIfUsed()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
};
struct D2LockStrc
{
    D2CriticalSectionStrc* pSection;        // 0x00
};
struct Target_140090FE0;
// A named file of the store: its lock, shared with the store, and its contents.
struct File_1407C71E0 : D2LockStrc
{
    RefCount_1407C71E0* pRefCount;          // 0x08
    Target_140090FE0* pContents;              // 0x10
    ~File_1407C71E0()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
struct Store_1407C71E0
{
    File_1407C71E0 sub_00000001407CB8B0(int nFolder, const char* szName);   // 0x00000001407CB8B0
};
struct State_1407CA910;
State_1407CA910* sub_00000001407CA910();   // 0x00000001407CA910
void sub_0000000140090F10(D2LockStrc* pUnused, D2LockStrc& tLock);   // 0x0000000140090F10
// iblis: differs nothing passes the unused first argument; this view hands over the lock itself, as 0x140090FE0 does
struct _RTL_SRWLOCK_STUB;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK_STUB* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK_STUB* pLock);
struct Buffer_1407CD630
{
    unsigned int Write(const void* pSource, unsigned int nLength);   // 0x00000001407CD630
};
Buffer_1407CD630* sub_00000001407C9A20(Target_140090FE0* pContents, const char* szName, bool bQuiet);   // 0x00000001407C9A20
extern "C" unsigned long long __cdecl strlen(const char* sz);
#pragma intrinsic(strlen)
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780
// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
// RapidJSON 1.1: the output buffer, the pretty writer and the value's Accept.
void sub_000000014157AA04(void* pMemory);   // 0x000000014157AA04
// iblis: differs this is free: the block to release is passed in rcx
struct Stack_140C27910;
void Expand(Stack_140C27910* pStack, unsigned long long nCount);   // 0x0000000140097640
struct Stack_1407C71E0
{
    void* allocator_;                       // 0x00
    void* ownAllocator_;                    // 0x08
    char* stack_;                           // 0x10
    char* stackTop_;                        // 0x18
    char* stackEnd_;                        // 0x20
    unsigned long long initialCapacity_;    // 0x28
    __forceinline Stack_1407C71E0(void* pAllocator, unsigned long long nCapacity) : allocator_(pAllocator), ownAllocator_(0), stack_(0), stackTop_(0), stackEnd_(0), initialCapacity_(nCapacity) {}
    __forceinline ~Stack_1407C71E0()
    {
        sub_000000014157AA04(stack_);
        void* const pOwn = ownAllocator_;
        IAllocator* const pMemory = GetAllocator();
        if (pOwn)
            pMemory->Free(pOwn);
    }
    __forceinline char* PushChar()
    {
        if (static_cast<long long>(sizeof(char)) > stackEnd_ - stackTop_)
            Expand(reinterpret_cast<Stack_140C27910*>(this), 1);
        char* const pTop = stackTop_;
        stackTop_ += 1;
        return pTop;
    }
};
struct StringBuffer_1407C71E0
{
    Stack_1407C71E0 stack_;                        // 0x00
    __forceinline StringBuffer_1407C71E0(void* pAllocator = 0, unsigned long long nCapacity = 256) : stack_(pAllocator, nCapacity) {}
    __forceinline const char* GetString()
    {
        *stack_.PushChar() = 0;
        stack_.stackTop_ -= 1;
        return stack_.stack_;
    }
};
struct Writer_1407C71E0
{
    StringBuffer_1407C71E0* os_;                   // 0x00
    Stack_1407C71E0 level_stack_;                  // 0x08
    int maxDecimalPlaces_;                  // 0x38
    bool hasRoot_;                          // 0x3C
    __forceinline Writer_1407C71E0(StringBuffer_1407C71E0& os) : os_(&os), level_stack_(0, 512), maxDecimalPlaces_(324), hasRoot_(false) {}
};
struct PrettyWriter_140095C90 : Writer_1407C71E0
{
    char indentChar_;                       // 0x40
    unsigned int indentCharCount_;          // 0x44
    int formatOptions_;                     // 0x48
    __forceinline PrettyWriter_140095C90(StringBuffer_1407C71E0& os) : Writer_1407C71E0(os), indentChar_(' '), indentCharCount_(4), formatOptions_(0) {}
};
struct GenericValue_140095C90
{
    bool Accept(PrettyWriter_140095C90& handler) const;   // 0x0000000140095C90
};
struct Object_00000001407C68F0 : GenericValue_140095C90 {};
Object_00000001407C68F0* sub_00000001407C68F0();   // 0x00000001407C68F0
// The Steam client's table and the lookup of its user stats interface.
struct Context_1407C71E0
{
    void* pStats;                           // 0x00
};
struct Client_1407C71E0
{
    char unk0x00[0x80];
    Context_1407C71E0* (*pfnContextInit)(void* pContextData);   // 0x80
};
struct sub_00000001407B6C00_ClientPtr;
extern sub_00000001407B6C00_ClientPtr g_0000000141F40E20;   // 0x0000000141F40E20
// iblis: differs the Steam client table, seen here through its context-init entry at +0x80
extern char g_000000014198BDE8[];   // 0x000000014198BDE8
struct Context_140145EC0;
extern Context_140145EC0 g_000000014198BDF8;   // 0x000000014198BDF8
static __forceinline void* SteamInterface()
{
    Context_1407C71E0* pContext;
    if ((*(Client_1407C71E0**)&g_0000000141F40E20))
    {
        Context_1407C71E0* (*const pfnContextInit)(void*) = (*(Client_1407C71E0**)&g_0000000141F40E20)->pfnContextInit;
        pContext = pfnContextInit(g_000000014198BDE8);
    }
    else
        pContext = reinterpret_cast<Context_1407C71E0*>(&g_000000014198BDF8);
    return pContext->pStats;
}
extern bool g_0000000141EF7036;   // 0x0000000141EF7036
extern _RTL_SRWLOCK_STUB g_0000000141E2A0D0;   // 0x0000000141E2A0D0

// Writes the achievement tracker as JSON to its file in the settings folder; false without Steam or before it is loaded.
// 0x00000001407C71E0
bool sub_00000001407C71E0()
{
    if (!SteamInterface() || !g_0000000141EF7036)
        return false;
    Store_1407C71E0* pStore = static_cast<Store_1407C71E0*>(((void*)sub_00000001407CA910()));
    File_1407C71E0 tFile = pStore->sub_00000001407CB8B0(0, "Settings");
    sub_0000000140090F10(&tFile, tFile);
    {
        Buffer_1407CD630* pBuffer = sub_00000001407C9A20(tFile.pContents, "AchievementTracker.json", false);
        StringBuffer_1407C71E0 tText;
        PrettyWriter_140095C90 tWriter(tText);
        AcquireSRWLockExclusive(&g_0000000141E2A0D0);
        const Object_00000001407C68F0* pTracker = sub_00000001407C68F0();
        pTracker->Accept(tWriter);
        ReleaseSRWLockExclusive(&g_0000000141E2A0D0);
        const char* const szText = tText.GetString();
        pBuffer->Write(szText, static_cast<unsigned int>(strlen(szText)));
    }
    LeaveCriticalSection(tFile.pSection);
    return true;
}
