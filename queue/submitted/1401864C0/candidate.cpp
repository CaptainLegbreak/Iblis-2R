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
struct Stack_1401864C0
{
    void* allocator_;                       // 0x00
    void* ownAllocator_;                    // 0x08
    char* stack_;                           // 0x10
    char* stackTop_;                        // 0x18
    char* stackEnd_;                        // 0x20
    unsigned long long initialCapacity_;    // 0x28
    __forceinline Stack_1401864C0(void* pAllocator, unsigned long long nCapacity) : allocator_(pAllocator), ownAllocator_(0), stack_(0), stackTop_(0), stackEnd_(0), initialCapacity_(nCapacity) {}
    __forceinline ~Stack_1401864C0()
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
struct StringBuffer_1401864C0
{
    Stack_1401864C0 stack_;                        // 0x00
    __forceinline StringBuffer_1401864C0(void* pAllocator = 0, unsigned long long nCapacity = 256) : stack_(pAllocator, nCapacity) {}
    __forceinline const char* GetString()
    {
        *stack_.PushChar() = 0;
        stack_.stackTop_ -= 1;
        return stack_.stack_;
    }
};
struct Writer_1401864C0
{
    StringBuffer_1401864C0* os_;                   // 0x00
    Stack_1401864C0 level_stack_;                  // 0x08
    int maxDecimalPlaces_;                  // 0x38
    bool hasRoot_;                          // 0x3C
    __forceinline Writer_1401864C0(StringBuffer_1401864C0& os) : os_(&os), level_stack_(0, 512), maxDecimalPlaces_(324), hasRoot_(false) {}
};
struct PrettyWriter_140095C90 : Writer_1401864C0
{
    char indentChar_;                       // 0x40
    unsigned int indentCharCount_;          // 0x44
    int formatOptions_;                     // 0x48
    __forceinline PrettyWriter_140095C90(StringBuffer_1401864C0& os) : Writer_1401864C0(os), indentChar_(' '), indentCharCount_(4), formatOptions_(0) {}
};
struct GenericValue_140095C90
{
    bool Accept(PrettyWriter_140095C90& handler) const;   // 0x0000000140095C90
};
struct Object_14006A120;
void Clear(void* pObject);   // 0x0000000140069EC0
void sub_000000014006A120(Object_14006A120* pObject);   // 0x000000014006A120
// A JSON document that may be there or not.
struct OptionalDocument_1401864C0
{
    __declspec(align(16)) char aDocument[0x60];   // 0x00
    bool bHasValue;                         // 0x60
    __forceinline GenericValue_140095C90& Get() { return *reinterpret_cast<GenericValue_140095C90*>(aDocument); }
    __forceinline ~OptionalDocument_1401864C0()
    {
        if (bHasValue)
        {
            Clear(aDocument);
            sub_000000014006A120(reinterpret_cast<Object_14006A120*>(aDocument + 0x20));
        }
    }
};
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct String_1401864C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18
    __forceinline String_1401864C0(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), pText, nLength); }
};
static __forceinline unsigned long long Length(const char* sz) { return *sz ? strlen(sz) : 0; }
struct Buffer;
struct Object_14013F7D0;
void* sub_000000014013FD80();   // 0x000000014013FD80
Buffer* sub_000000014013F7D0(Object_14013F7D0* pObject);   // 0x000000014013F7D0
OptionalDocument_1401864C0 sub_00000001401866B0(const Buffer* pFilter);   // 0x00000001401866B0
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

// The current loot filter as JSON text; empty when it can't be written as a document.
// 0x00000001401864C0
String_1401864C0 sub_00000001401864C0()
{
    OptionalDocument_1401864C0 tDocument = sub_00000001401866B0(sub_000000014013F7D0(static_cast<Object_14013F7D0*>(sub_000000014013FD80())));
    if (!tDocument.bHasValue)
        return String_1401864C0(g_00000001415F6C40, 0);
    StringBuffer_1401864C0 tText;
    PrettyWriter_140095C90 tWriter(tText);
    tDocument.Get().Accept(tWriter);
    const char* const szText = tText.GetString();
    return String_1401864C0(szText, Length(szText));
}
