extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);

// std::shared_ptr control block.
struct RefCount_140756670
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
struct Target_140080350;
// A named file of the store: its lock, shared with the store, and its contents.
struct File_140756670 : D2LockStrc
{
    RefCount_140756670* pRefCount;          // 0x08
    Target_140080350* pContents;              // 0x10
    ~File_140756670()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
struct Store_140756670
{
    File_140756670 sub_000000014075ABC0(int nFolder, const char* szName);   // 0x000000014075ABC0
};
struct State_140759B70;
State_140759B70* sub_0000000140759B70();   // 0x0000000140759B70
void sub_0000000140080280(D2LockStrc* pUnused, D2LockStrc& tLock);   // 0x0000000140080280
// iblis: differs nothing passes the unused first argument; this view hands over the lock itself, as 0x140080350 does
struct _RTL_SRWLOCK_STUB;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK_STUB* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK_STUB* pLock);
struct Buffer_14075C6F0
{
    unsigned int Write(const void* pSource, unsigned int nLength);   // 0x000000014075C6F0
};
Buffer_14075C6F0* sub_0000000140758CE0(Target_140080350* pContents, const char* szName, bool bQuiet);   // 0x0000000140758CE0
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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
// RapidJSON 1.1: the output buffer, the pretty writer and the value's Accept.
void sub_00000001414E8158(void* pMemory);   // 0x00000001414E8158
// iblis: differs this is free: the block to release is passed in rcx
struct Stack_140BACA20;
void Expand(Stack_140BACA20* pStack, unsigned long long nCount);   // 0x0000000140086FF0
struct Stack_140756670
{
    void* allocator_;                       // 0x00
    void* ownAllocator_;                    // 0x08
    char* stack_;                           // 0x10
    char* stackTop_;                        // 0x18
    char* stackEnd_;                        // 0x20
    unsigned long long initialCapacity_;    // 0x28
    __forceinline Stack_140756670(void* pAllocator, unsigned long long nCapacity) : allocator_(pAllocator), ownAllocator_(0), stack_(0), stackTop_(0), stackEnd_(0), initialCapacity_(nCapacity) {}
    __forceinline ~Stack_140756670()
    {
        sub_00000001414E8158(stack_);
        void* const pOwn = ownAllocator_;
        IAllocator* const pMemory = GetAllocator();
        if (pOwn)
            pMemory->Free(pOwn);
    }
    __forceinline char* PushChar()
    {
        if (static_cast<long long>(sizeof(char)) > stackEnd_ - stackTop_)
            Expand(reinterpret_cast<Stack_140BACA20*>(this), 1);
        char* const pTop = stackTop_;
        stackTop_ += 1;
        return pTop;
    }
};
struct StringBuffer_140756670
{
    Stack_140756670 stack_;                        // 0x00
    __forceinline StringBuffer_140756670(void* pAllocator = 0, unsigned long long nCapacity = 256) : stack_(pAllocator, nCapacity) {}
    __forceinline const char* GetString()
    {
        *stack_.PushChar() = 0;
        stack_.stackTop_ -= 1;
        return stack_.stack_;
    }
};
struct Writer_140756670
{
    StringBuffer_140756670* os_;                   // 0x00
    Stack_140756670 level_stack_;                  // 0x08
    int maxDecimalPlaces_;                  // 0x38
    bool hasRoot_;                          // 0x3C
    __forceinline Writer_140756670(StringBuffer_140756670& os) : os_(&os), level_stack_(0, 512), maxDecimalPlaces_(324), hasRoot_(false) {}
};
struct PrettyWriter_140085640 : Writer_140756670
{
    char indentChar_;                       // 0x40
    unsigned int indentCharCount_;          // 0x44
    int formatOptions_;                     // 0x48
    __forceinline PrettyWriter_140085640(StringBuffer_140756670& os) : Writer_140756670(os), indentChar_(' '), indentCharCount_(4), formatOptions_(0) {}
};
struct GenericValue_140085640
{
    bool Accept(PrettyWriter_140085640& handler) const;   // 0x0000000140085640
};
struct Object_0000000140755B80 : GenericValue_140085640 {};
Object_0000000140755B80* sub_0000000140755B80();   // 0x0000000140755B80
// The Steam client's table and the lookup of its user stats interface.
struct Context_140756670
{
    void* pStats;                           // 0x00
};
struct Client_140756670
{
    char unk0x00[0x80];
    Context_140756670* (*pfnContextInit)(void* pContextData);   // 0x80
};
struct sub_0000000140746EF0_ClientPtr;
extern sub_0000000140746EF0_ClientPtr g_0000000141E51BB0;   // 0x0000000141E51BB0
// iblis: differs the Steam client table, seen here through its context-init entry at +0x80
extern char g_000000014189CDE8[];   // 0x000000014189CDE8
struct Context_1401203D0;
extern Context_1401203D0 g_000000014189CDF8;   // 0x000000014189CDF8
static __forceinline void* SteamInterface()
{
    Context_140756670* pContext;
    if ((*(Client_140756670**)&g_0000000141E51BB0))
    {
        Context_140756670* (*const pfnContextInit)(void*) = (*(Client_140756670**)&g_0000000141E51BB0)->pfnContextInit;
        pContext = pfnContextInit(g_000000014189CDE8);
    }
    else
        pContext = reinterpret_cast<Context_140756670*>(&g_000000014189CDF8);
    return pContext->pStats;
}
extern bool g_0000000141E07BCE;   // 0x0000000141E07BCE
extern _RTL_SRWLOCK_STUB g_0000000141D3AE20;   // 0x0000000141D3AE20

// Writes the achievement tracker as JSON to its file in the settings folder; false without Steam or before it is loaded.
// 0x0000000140756670
bool sub_0000000140756670()
{
    if (!SteamInterface() || !g_0000000141E07BCE)
        return false;
    Store_140756670* pStore = static_cast<Store_140756670*>(((void*)sub_0000000140759B70()));
    File_140756670 tFile = pStore->sub_000000014075ABC0(0, "Settings");
    sub_0000000140080280(&tFile, tFile);
    {
        Buffer_14075C6F0* pBuffer = sub_0000000140758CE0(tFile.pContents, "AchievementTracker.json", false);
        StringBuffer_140756670 tText;
        PrettyWriter_140085640 tWriter(tText);
        AcquireSRWLockExclusive(&g_0000000141D3AE20);
        const Object_0000000140755B80* pTracker = sub_0000000140755B80();
        pTracker->Accept(tWriter);
        ReleaseSRWLockExclusive(&g_0000000141D3AE20);
        const char* const szText = tText.GetString();
        pBuffer->Write(szText, static_cast<unsigned int>(strlen(szText)));
    }
    LeaveCriticalSection(tFile.pSection);
    return true;
}
