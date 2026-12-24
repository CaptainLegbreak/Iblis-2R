extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);

// std::shared_ptr control block.
struct RefCount_140082A00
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
struct File_140082A00 : D2LockStrc
{
    RefCount_140082A00* pRefCount;          // 0x08
    Target_140080350* pContents;              // 0x10
    ~File_140082A00()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
void sub_0000000140080280(D2LockStrc* pUnused, D2LockStrc& tLock);   // 0x0000000140080280
// iblis: differs nothing passes the unused first argument; this view hands over the lock itself, as 0x140080350 does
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
struct Stack_140082A00
{
    void* allocator_;                       // 0x00
    void* ownAllocator_;                    // 0x08
    char* stack_;                           // 0x10
    char* stackTop_;                        // 0x18
    char* stackEnd_;                        // 0x20
    unsigned long long initialCapacity_;    // 0x28
    __forceinline Stack_140082A00(void* pAllocator, unsigned long long nCapacity) : allocator_(pAllocator), ownAllocator_(0), stack_(0), stackTop_(0), stackEnd_(0), initialCapacity_(nCapacity) {}
    __forceinline ~Stack_140082A00()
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
struct StringBuffer_140082A00
{
    Stack_140082A00 stack_;                        // 0x00
    __forceinline StringBuffer_140082A00(void* pAllocator = 0, unsigned long long nCapacity = 256) : stack_(pAllocator, nCapacity) {}
    __forceinline const char* GetString()
    {
        *stack_.PushChar() = 0;
        stack_.stackTop_ -= 1;
        return stack_.stack_;
    }
};
struct Writer_140082A00
{
    StringBuffer_140082A00* os_;                   // 0x00
    Stack_140082A00 level_stack_;                  // 0x08
    int maxDecimalPlaces_;                  // 0x38
    bool hasRoot_;                          // 0x3C
    __forceinline Writer_140082A00(StringBuffer_140082A00& os) : os_(&os), level_stack_(0, 512), maxDecimalPlaces_(324), hasRoot_(false) {}
};
struct PrettyWriter_140085640 : Writer_140082A00
{
    char indentChar_;                       // 0x40
    unsigned int indentCharCount_;          // 0x44
    int formatOptions_;                     // 0x48
    __forceinline PrettyWriter_140085640(StringBuffer_140082A00& os) : Writer_140082A00(os), indentChar_(' '), indentCharCount_(4), formatOptions_(0) {}
};
struct GenericValue_140085640
{
    bool Accept(PrettyWriter_140085640& handler) const;   // 0x0000000140085640
};
struct Object_140064AF0;
void Clear(void* pObject);   // 0x0000000140064970
void sub_0000000140064AF0(Object_140064AF0* pObject);   // 0x0000000140064AF0
// A JSON document that may be there or not.
struct OptionalDocument_140082A00
{
    __declspec(align(16)) char aDocument[0x60];   // 0x00
    bool bHasValue;                         // 0x60
    __forceinline GenericValue_140085640& Get() { return *reinterpret_cast<GenericValue_140085640*>(aDocument); }
    __forceinline ~OptionalDocument_140082A00()
    {
        if (bHasValue)
        {
            Clear(aDocument);
            sub_0000000140064AF0(reinterpret_cast<Object_140064AF0*>(aDocument + 0x20));
        }
    }
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_140082A00
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18
    __forceinline String_140082A00() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000F) { aBuffer[0] = 0; }
    __forceinline ~String_140082A00()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
void* sub_0000000140084AD0(void* pThis, const char* szFormat, ...);   // 0x0000000140084AD0
struct Filter_140082A00
{
    char pad000[0x18];
    const char* szName;                     // 0x18
};
OptionalDocument_140082A00 sub_0000000140151DE0(const Filter_140082A00* pFilter);   // 0x0000000140151DE0
struct OptionalFile_140082A00
{
    File_140082A00 tFile;                          // 0x00
    bool bHasValue;                         // 0x18
};

// Writes a loot filter as JSON to its own ".fltr" file in the settings folder; false without a folder or a document.
// 0x0000000140082A00
bool sub_0000000140082A00(OptionalFile_140082A00* pFolder, const Filter_140082A00* pFilter)
{
    if (!pFolder->bHasValue)
        return false;
    OptionalDocument_140082A00 tDocument = sub_0000000140151DE0(pFilter);
    if (!tDocument.bHasValue)
        return false;
    StringBuffer_140082A00 tText;
    PrettyWriter_140085640 tWriter(tText);
    tDocument.Get().Accept(tWriter);
    String_140082A00 tPath;
    sub_0000000140084AD0(&tPath, "%s%s", pFilter->szName, ".fltr");
    sub_0000000140080280(&pFolder->tFile, pFolder->tFile);
    Buffer_14075C6F0* pBuffer = sub_0000000140758CE0(pFolder->tFile.pContents, tPath.pData, true);
    const char* const szText = tText.GetString();
    pBuffer->Write(szText, static_cast<unsigned int>(strlen(szText)));
    LeaveCriticalSection(pFolder->tFile.pSection);
    return true;
}
