extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);

// std::shared_ptr control block.
struct RefCount_14075B5F0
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
struct Json_14075B530;
// A named file of the store: its lock, shared with the store, and its contents.
struct File_14075B530 : D2LockStrc
{
    RefCount_14075B5F0* pRefCount;          // 0x08
    Json_14075B530* pContents;              // 0x10
    ~File_14075B530()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
struct Target_140080350;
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
struct Stack_14075B5F0
{
    void* allocator_;                       // 0x00
    void* ownAllocator_;                    // 0x08
    char* stack_;                           // 0x10
    char* stackTop_;                        // 0x18
    char* stackEnd_;                        // 0x20
    unsigned long long initialCapacity_;    // 0x28
    __forceinline Stack_14075B5F0(void* pAllocator, unsigned long long nCapacity) : allocator_(pAllocator), ownAllocator_(0), stack_(0), stackTop_(0), stackEnd_(0), initialCapacity_(nCapacity) {}
    __forceinline ~Stack_14075B5F0()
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
struct StringBuffer_14075B5F0
{
    Stack_14075B5F0 stack_;                        // 0x00
    __forceinline StringBuffer_14075B5F0(void* pAllocator = 0, unsigned long long nCapacity = 256) : stack_(pAllocator, nCapacity) {}
    __forceinline const char* GetString()
    {
        *stack_.PushChar() = 0;
        stack_.stackTop_ -= 1;
        return stack_.stack_;
    }
};
struct Writer_14075B5F0
{
    StringBuffer_14075B5F0* os_;                   // 0x00
    Stack_14075B5F0 level_stack_;                  // 0x08
    int maxDecimalPlaces_;                  // 0x38
    bool hasRoot_;                          // 0x3C
    __forceinline Writer_14075B5F0(StringBuffer_14075B5F0& os) : os_(&os), level_stack_(0, 512), maxDecimalPlaces_(324), hasRoot_(false) {}
};
struct PrettyWriter_140085640 : Writer_14075B5F0
{
    char indentChar_;                       // 0x40
    unsigned int indentCharCount_;          // 0x44
    int formatOptions_;                     // 0x48
    __forceinline PrettyWriter_140085640(StringBuffer_14075B5F0& os) : Writer_14075B5F0(os), indentChar_(' '), indentCharCount_(4), formatOptions_(0) {}
};
struct GenericValue_140085640
{
    bool Accept(PrettyWriter_140085640& handler) const;   // 0x0000000140085640
};
struct Handle_140080350
{
    D2CriticalSectionStrc* pLock;           // 0x00
    RefCount_14075B5F0* pRep;                      // 0x08
    Target_140080350* pTarget;              // 0x10
    Handle_140080350(const File_14075B530& tFile)
    {
        RefCount_14075B5F0* const pCount = tFile.pRefCount;
        pLock = tFile.pSection;
        pRep = pCount;
        if (pRep && !pRep->AddRefIfUsed())
            pLock = nullptr;
        pTarget = reinterpret_cast<Target_140080350*>(tFile.pContents);
    }
    Handle_140080350(const Handle_140080350& tOther);
};
void sub_00000001407591F0(Target_140080350* pTarget, Handle_140080350 tHandle);   // 0x00000001407591F0
struct Member_0000000140064AF0
{
    ~Member_0000000140064AF0();   // 0x0000000140064AF0
    char aData[0x38];
};
// The settings: a JSON document, built on first use.
struct Object_0000000140755B80 : GenericValue_140085640
{
    Object_0000000140755B80();   // 0x0000000140063E90
    ~Object_0000000140755B80() { Clear(); }
    void Clear();   // 0x0000000140064970

    char aHead[0x20];                       // 0x00
    Member_0000000140064AF0 tMember;        // 0x20
};
__forceinline Object_0000000140755B80* TheSettings()
{
    static Object_0000000140755B80 s_tObject;
    return &s_tObject;
}
extern bool g_0000000141CFB8D2;   // 0x0000000141CFB8D2
struct _RTL_SRWLOCK_STUB;
extern _RTL_SRWLOCK_STUB g_0000000141D3AED0;   // 0x0000000141D3AED0
struct Flags_14075B5F0
{
    char pad000[0x37C];
    int nFlags;                             // 0x37C
};
struct Access_14075B530
{
    int& nValue;                            // 0x00
    File_14075B530* pFile;                  // 0x08
    void sub_000000014075B5F0(Json_14075B530* pContents);
};

// Writes the settings as JSON to their file, and has the folder written when the value is 1.
// 0x000000014075B5F0
void Access_14075B530::sub_000000014075B5F0(Json_14075B530* pContents)
{
    Target_140080350* const pTarget = reinterpret_cast<Target_140080350*>(pContents);
    if (g_0000000141CFB8D2)
        reinterpret_cast<Flags_14075B5F0*>(pContents)->nFlags = 1;
    Buffer_14075C6F0* pBuffer = sub_0000000140758CE0(pTarget, "Settings.json", false);
    StringBuffer_14075B5F0 tText;
    PrettyWriter_140085640 tWriter(tText);
    AcquireSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(&g_0000000141D3AED0));
    TheSettings()->Accept(tWriter);
    ReleaseSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(&g_0000000141D3AED0));
    const char* const szText = tText.GetString();
    pBuffer->Write(szText, static_cast<unsigned int>(strlen(szText)));
    if (nValue == 1)
        sub_00000001407591F0(pTarget, Handle_140080350(*pFile));
}
