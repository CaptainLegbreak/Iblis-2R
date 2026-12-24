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
struct Stack_140151BF0
{
    void* allocator_;                       // 0x00
    void* ownAllocator_;                    // 0x08
    char* stack_;                           // 0x10
    char* stackTop_;                        // 0x18
    char* stackEnd_;                        // 0x20
    unsigned long long initialCapacity_;    // 0x28
    __forceinline Stack_140151BF0(void* pAllocator, unsigned long long nCapacity) : allocator_(pAllocator), ownAllocator_(0), stack_(0), stackTop_(0), stackEnd_(0), initialCapacity_(nCapacity) {}
    __forceinline ~Stack_140151BF0()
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
struct StringBuffer_140151BF0
{
    Stack_140151BF0 stack_;                        // 0x00
    __forceinline StringBuffer_140151BF0(void* pAllocator = 0, unsigned long long nCapacity = 256) : stack_(pAllocator, nCapacity) {}
    __forceinline const char* GetString()
    {
        *stack_.PushChar() = 0;
        stack_.stackTop_ -= 1;
        return stack_.stack_;
    }
};
struct Writer_140151BF0
{
    StringBuffer_140151BF0* os_;                   // 0x00
    Stack_140151BF0 level_stack_;                  // 0x08
    int maxDecimalPlaces_;                  // 0x38
    bool hasRoot_;                          // 0x3C
    __forceinline Writer_140151BF0(StringBuffer_140151BF0& os) : os_(&os), level_stack_(0, 512), maxDecimalPlaces_(324), hasRoot_(false) {}
};
struct PrettyWriter_140085640 : Writer_140151BF0
{
    char indentChar_;                       // 0x40
    unsigned int indentCharCount_;          // 0x44
    int formatOptions_;                     // 0x48
    __forceinline PrettyWriter_140085640(StringBuffer_140151BF0& os) : Writer_140151BF0(os), indentChar_(' '), indentCharCount_(4), formatOptions_(0) {}
};
struct GenericValue_140085640
{
    bool Accept(PrettyWriter_140085640& handler) const;   // 0x0000000140085640
};
struct Object_140064AF0;
void Clear(void* pObject);   // 0x0000000140064970
void sub_0000000140064AF0(Object_140064AF0* pObject);   // 0x0000000140064AF0
// A JSON document that may be there or not.
struct OptionalDocument_140151BF0
{
    __declspec(align(16)) char aDocument[0x60];   // 0x00
    bool bHasValue;                         // 0x60
    __forceinline GenericValue_140085640& Get() { return *reinterpret_cast<GenericValue_140085640*>(aDocument); }
    __forceinline ~OptionalDocument_140151BF0()
    {
        if (bHasValue)
        {
            Clear(aDocument);
            sub_0000000140064AF0(reinterpret_cast<Object_140064AF0*>(aDocument + 0x20));
        }
    }
};
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_140151BF0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18
    __forceinline String_140151BF0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), pText, nLength); }
};
static __forceinline unsigned long long Length(const char* sz) { return *sz ? strlen(sz) : 0; }
struct Buffer;
struct Object_14011A390;
void* sub_000000014011A940();   // 0x000000014011A940
Buffer* sub_000000014011A390(Object_14011A390* pObject);   // 0x000000014011A390
OptionalDocument_140151BF0 sub_0000000140151DE0(const Buffer* pFilter);   // 0x0000000140151DE0

// The current loot filter as JSON text; empty when it can't be written as a document.
// 0x0000000140151BF0
String_140151BF0 sub_0000000140151BF0()
{
    OptionalDocument_140151BF0 tDocument = sub_0000000140151DE0(sub_000000014011A390(static_cast<Object_14011A390*>(sub_000000014011A940())));
    if (!tDocument.bHasValue)
        return String_140151BF0("", 0);
    StringBuffer_140151BF0 tText;
    PrettyWriter_140085640 tWriter(tText);
    tDocument.Get().Accept(tWriter);
    const char* const szText = tText.GetString();
    return String_140151BF0(szText, Length(szText));
}
