extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);

// std::shared_ptr control block.
struct RefCount_140093650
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
struct File_140093650 : D2LockStrc
{
    RefCount_140093650* pRefCount;          // 0x08
    Target_140090FE0* pContents;              // 0x10
    ~File_140093650()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
void sub_0000000140090F10(D2LockStrc* pUnused, D2LockStrc& tLock);   // 0x0000000140090F10
// iblis: differs nothing passes the unused first argument; this view hands over the lock itself, as 0x140090FE0 does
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
struct Stack_140093650
{
    void* allocator_;                       // 0x00
    void* ownAllocator_;                    // 0x08
    char* stack_;                           // 0x10
    char* stackTop_;                        // 0x18
    char* stackEnd_;                        // 0x20
    unsigned long long initialCapacity_;    // 0x28
    __forceinline Stack_140093650(void* pAllocator, unsigned long long nCapacity) : allocator_(pAllocator), ownAllocator_(0), stack_(0), stackTop_(0), stackEnd_(0), initialCapacity_(nCapacity) {}
    __forceinline ~Stack_140093650()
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
struct StringBuffer_140093650
{
    Stack_140093650 stack_;                        // 0x00
    __forceinline StringBuffer_140093650(void* pAllocator = 0, unsigned long long nCapacity = 256) : stack_(pAllocator, nCapacity) {}
    __forceinline const char* GetString()
    {
        *stack_.PushChar() = 0;
        stack_.stackTop_ -= 1;
        return stack_.stack_;
    }
};
struct Writer_140093650
{
    StringBuffer_140093650* os_;                   // 0x00
    Stack_140093650 level_stack_;                  // 0x08
    int maxDecimalPlaces_;                  // 0x38
    bool hasRoot_;                          // 0x3C
    __forceinline Writer_140093650(StringBuffer_140093650& os) : os_(&os), level_stack_(0, 512), maxDecimalPlaces_(324), hasRoot_(false) {}
};
struct PrettyWriter_140095C90 : Writer_140093650
{
    char indentChar_;                       // 0x40
    unsigned int indentCharCount_;          // 0x44
    int formatOptions_;                     // 0x48
    __forceinline PrettyWriter_140095C90(StringBuffer_140093650& os) : Writer_140093650(os), indentChar_(' '), indentCharCount_(4), formatOptions_(0) {}
};
struct GenericValue_140095C90
{
    bool Accept(PrettyWriter_140095C90& handler) const;   // 0x0000000140095C90
};
struct Object_14006A120;
void Clear(void* pObject);   // 0x0000000140069EC0
void sub_000000014006A120(Object_14006A120* pObject);   // 0x000000014006A120
// A JSON document that may be there or not.
struct OptionalDocument_140093650
{
    __declspec(align(16)) char aDocument[0x60];   // 0x00
    bool bHasValue;                         // 0x60
    __forceinline GenericValue_140095C90& Get() { return *reinterpret_cast<GenericValue_140095C90*>(aDocument); }
    __forceinline ~OptionalDocument_140093650()
    {
        if (bHasValue)
        {
            Clear(aDocument);
            sub_000000014006A120(reinterpret_cast<Object_14006A120*>(aDocument + 0x20));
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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140093650
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18
    __forceinline String_140093650() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000F) { aBuffer[0] = 0; }
    __forceinline ~String_140093650()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
void* sub_000000014005EDE0(void* pThis, const char* szFormat, ...);   // 0x000000014005EDE0
struct Filter_140093650
{
    char pad000[0x18];
    const char* szName;                     // 0x18
};
OptionalDocument_140093650 sub_00000001401866B0(const Filter_140093650* pFilter);   // 0x00000001401866B0
struct OptionalFile_140093650
{
    File_140093650 tFile;                          // 0x00
    bool bHasValue;                         // 0x18
};

// Writes a loot filter as JSON to its own ".fltr" file in the settings folder; false without a folder or a document.
// 0x0000000140093650
bool sub_0000000140093650(OptionalFile_140093650* pFolder, const Filter_140093650* pFilter)
{
    if (!pFolder->bHasValue)
        return false;
    OptionalDocument_140093650 tDocument = sub_00000001401866B0(pFilter);
    if (!tDocument.bHasValue)
        return false;
    StringBuffer_140093650 tText;
    PrettyWriter_140095C90 tWriter(tText);
    tDocument.Get().Accept(tWriter);
    String_140093650 tPath;
    sub_000000014005EDE0(&tPath, "%s%s", pFilter->szName, ".fltr");
    sub_0000000140090F10(&pFolder->tFile, pFolder->tFile);
    Buffer_1407CD630* pBuffer = sub_00000001407C9A20(pFolder->tFile.pContents, tPath.pData, true);
    const char* const szText = tText.GetString();
    pBuffer->Write(szText, static_cast<unsigned int>(strlen(szText)));
    LeaveCriticalSection(pFolder->tFile.pSection);
    return true;
}
