extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);

// std::shared_ptr control block.
struct RefCount_1407CC510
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
struct Json_1407CC450;
// A named file of the store: its lock, shared with the store, and its contents.
struct File_1407CC450 : D2LockStrc
{
    RefCount_1407CC510* pRefCount;          // 0x08
    Json_1407CC450* pContents;              // 0x10
    ~File_1407CC450()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
struct Target_140090FE0;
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
struct Stack_1407CC510
{
    void* allocator_;                       // 0x00
    void* ownAllocator_;                    // 0x08
    char* stack_;                           // 0x10
    char* stackTop_;                        // 0x18
    char* stackEnd_;                        // 0x20
    unsigned long long initialCapacity_;    // 0x28
    __forceinline Stack_1407CC510(void* pAllocator, unsigned long long nCapacity) : allocator_(pAllocator), ownAllocator_(0), stack_(0), stackTop_(0), stackEnd_(0), initialCapacity_(nCapacity) {}
    __forceinline ~Stack_1407CC510()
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
struct StringBuffer_1407CC510
{
    Stack_1407CC510 stack_;                        // 0x00
    __forceinline StringBuffer_1407CC510(void* pAllocator = 0, unsigned long long nCapacity = 256) : stack_(pAllocator, nCapacity) {}
    __forceinline const char* GetString()
    {
        *stack_.PushChar() = 0;
        stack_.stackTop_ -= 1;
        return stack_.stack_;
    }
};
struct Writer_1407CC510
{
    StringBuffer_1407CC510* os_;                   // 0x00
    Stack_1407CC510 level_stack_;                  // 0x08
    int maxDecimalPlaces_;                  // 0x38
    bool hasRoot_;                          // 0x3C
    __forceinline Writer_1407CC510(StringBuffer_1407CC510& os) : os_(&os), level_stack_(0, 512), maxDecimalPlaces_(324), hasRoot_(false) {}
};
struct PrettyWriter_140095C90 : Writer_1407CC510
{
    char indentChar_;                       // 0x40
    unsigned int indentCharCount_;          // 0x44
    int formatOptions_;                     // 0x48
    __forceinline PrettyWriter_140095C90(StringBuffer_1407CC510& os) : Writer_1407CC510(os), indentChar_(' '), indentCharCount_(4), formatOptions_(0) {}
};
struct GenericValue_140095C90
{
    bool Accept(PrettyWriter_140095C90& handler) const;   // 0x0000000140095C90
};
struct Handle_140090FE0
{
    D2CriticalSectionStrc* pLock;           // 0x00
    RefCount_1407CC510* pRep;                      // 0x08
    Target_140090FE0* pTarget;              // 0x10
    Handle_140090FE0(const File_1407CC450& tFile)
    {
        RefCount_1407CC510* const pCount = tFile.pRefCount;
        pLock = tFile.pSection;
        pRep = pCount;
        if (pRep && !pRep->AddRefIfUsed())
            pLock = nullptr;
        pTarget = reinterpret_cast<Target_140090FE0*>(tFile.pContents);
    }
    Handle_140090FE0(const Handle_140090FE0& tOther);
};
void sub_00000001407C9F90(Target_140090FE0* pTarget, Handle_140090FE0 tHandle);   // 0x00000001407C9F90
struct Member_000000014006A120
{
    ~Member_000000014006A120();   // 0x000000014006A120
    char aData[0x38];
};
// The settings: a JSON document, built on first use.
struct Object_00000001407C68F0 : GenericValue_140095C90
{
    Object_00000001407C68F0();   // 0x0000000140069180
    ~Object_00000001407C68F0() { Clear(); }
    void Clear();   // 0x0000000140069EC0

    char aHead[0x20];                       // 0x00
    Member_000000014006A120 tMember;        // 0x20
};
__forceinline Object_00000001407C68F0* TheSettings()
{
    static Object_00000001407C68F0 s_tObject;
    return &s_tObject;
}
extern bool g_0000000141DEB0AA;   // 0x0000000141DEB0AA
struct _RTL_SRWLOCK_STUB;
extern _RTL_SRWLOCK_STUB g_0000000141E2A180;   // 0x0000000141E2A180
struct Flags_1407CC510
{
    char pad000[0x37C];
    int nFlags;                             // 0x37C
};
struct Access_1407CC450
{
    int& nValue;                            // 0x00
    File_1407CC450* pFile;                  // 0x08
    void sub_00000001407CC510(Json_1407CC450* pContents);
};

// Writes the settings as JSON to their file, and has the folder written when the value is 1.
// 0x00000001407CC510
void Access_1407CC450::sub_00000001407CC510(Json_1407CC450* pContents)
{
    Target_140090FE0* const pTarget = reinterpret_cast<Target_140090FE0*>(pContents);
    if (g_0000000141DEB0AA)
        reinterpret_cast<Flags_1407CC510*>(pContents)->nFlags = 1;
    Buffer_1407CD630* pBuffer = sub_00000001407C9A20(pTarget, "Settings.json", false);
    StringBuffer_1407CC510 tText;
    PrettyWriter_140095C90 tWriter(tText);
    AcquireSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(&g_0000000141E2A180));
    TheSettings()->Accept(tWriter);
    ReleaseSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(&g_0000000141E2A180));
    const char* const szText = tText.GetString();
    pBuffer->Write(szText, static_cast<unsigned int>(strlen(szText)));
    if (nValue == 1)
        sub_00000001407C9F90(pTarget, Handle_140090FE0(*pFile));
}
