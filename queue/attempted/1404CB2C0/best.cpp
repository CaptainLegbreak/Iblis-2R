// rapidjson GenericDocument::ParseStream for a bounded string cursor: parses with a reader on the stack (its parse
// stack using the document's allocator), keeps the parse result, moves the root value off the document's stack, then
// clears and frees that stack.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct Cursor_1404C5F20 { const unsigned char* pCur; void* p8; const unsigned char* pEnd; };
// the verified body, so the caller knows what it clobbers
// 0x00000001404C5F20
static __declspec(noinline) unsigned char sub_00000001404C5F20(Cursor_1404C5F20** ppCursor)
{
    Cursor_1404C5F20* pCursor = *ppCursor;
    if (pCursor->pCur == pCursor->pEnd)
        return 0;
    return *pCursor->pCur;
}

struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
struct Registry_14064ACE0;
void sub_0000000140BBDAF0(Registry_14064ACE0* pRegistry, void* pEntry);   // 0x0000000140BBDAF0
extern void* g_0000000141D0B0F0;   // 0x0000000141D0B0F0
extern _RTL_SRWLOCK g_0000000141D0B0F8;   // 0x0000000141D0B0F8

struct Value_1404CB2C0
{
    unsigned long long nData0;              // 0x00
    unsigned int nData8;                    // 0x08
    unsigned short nDataC;                  // 0x0C
    unsigned short nFlags;                  // 0x0E
};
void sub_000000014005F410(Value_1404CB2C0* pValue);   // 0x000000014005F410
// iblis: differs the value destructor; its verified body ignores the value it is handed

struct Stack_1404CB2C0
{
    void* pAllocator;                       // 0x00
    void* pOwnAllocator;                    // 0x08
    unsigned char* pStack;                  // 0x10
    unsigned char* pTop;                    // 0x18
    unsigned char* pEnd;                    // 0x20
    unsigned long long nInitialCapacity;    // 0x28
};
struct ParseResult_1404CB2C0
{
    int nCode;                              // 0x00
    unsigned long long nOffset;             // 0x08

    ParseResult_1404CB2C0() : nCode(0), nOffset(0) {}
    void Clear() { nCode = 0; nOffset = 0; }
    void Set(int nNewCode, unsigned long long nNewOffset) { nCode = nNewCode; nOffset = nNewOffset; }
};
struct Object_14006A120;
void sub_000000014006A120(Object_14006A120* pObject);   // 0x000000014006A120

struct Document_1404CB2C0;
struct Reader_1404CB2C0
{
    Stack_1404CB2C0 tStack;                 // 0x00
    ParseResult_1404CB2C0 tResult;          // 0x30
    int nState;                             // 0x40

    Reader_1404CB2C0(void* pAllocator)
    {
        tStack.pAllocator = pAllocator;
        tStack.pOwnAllocator = nullptr;
        tStack.pStack = nullptr;
        tStack.pTop = nullptr;
        tStack.pEnd = nullptr;
        tStack.nInitialCapacity = 0x100;
        nState = 2;
    }
    ~Reader_1404CB2C0() { sub_000000014006A120(reinterpret_cast<Object_14006A120*>(this)); }
    bool HasParseError() const { return tResult.nCode != 0; }
    void sub_00000001404CB9B0(Cursor_1404C5F20** ppIs, Document_1404CB2C0* pHandler);   // 0x00000001404CB9B0

    ParseResult_1404CB2C0 Parse(Cursor_1404C5F20** ppIs, Document_1404CB2C0* pHandler);
};

struct Document_1404CB2C0 : Value_1404CB2C0
{
    char _unk0x10[0x10];
    Stack_1404CB2C0 tStack;                 // 0x20
    ParseResult_1404CB2C0 tResult;          // 0x50

    void ClearStack()
    {
        tStack.pTop = tStack.pStack;
        void* pStack = tStack.pStack;
        AcquireSRWLockExclusive(&g_0000000141D0B0F8);
        sub_0000000140BBDAF0((Registry_14064ACE0*)g_0000000141D0B0F0, pStack);
        ReleaseSRWLockExclusive(&g_0000000141D0B0F8);
        tStack.pStack = nullptr;
        tStack.pTop = nullptr;
        tStack.pEnd = nullptr;
    }
    Document_1404CB2C0* sub_00000001404CB2C0(Cursor_1404C5F20** ppIs);
};
struct DocumentScope_1404CB2C0
{
    Document_1404CB2C0& tDocument;
    explicit DocumentScope_1404CB2C0(Document_1404CB2C0& tDoc) : tDocument(tDoc) {}
    ~DocumentScope_1404CB2C0() { tDocument.ClearStack(); }
};
struct ReaderScope_1404CB2C0
{
    Reader_1404CB2C0& tReader;
    explicit ReaderScope_1404CB2C0(Reader_1404CB2C0& tR) : tReader(tR) {}
    ~ReaderScope_1404CB2C0() { tReader.tStack.pTop = tReader.tStack.pStack; }
};

static __forceinline void Take_1404CB2C0(Cursor_1404C5F20** ppIs)
{
    Cursor_1404C5F20* p = *ppIs;
    if (p->pCur != p->pEnd)
        ++p->pCur;
}
static __forceinline char Peek_1404CB2C0(Cursor_1404C5F20** ppIs)
{
    Cursor_1404C5F20* p = *ppIs;
    return p->pCur != p->pEnd ? (char)*p->pCur : '\0';
}
static __forceinline unsigned long long Tell_1404CB2C0(Cursor_1404C5F20** ppIs)
{
    Cursor_1404C5F20* p = *ppIs;
    return p->pCur - (const unsigned char*)p->p8;
}
static __forceinline void SkipWhitespace_1404CB2C0(Cursor_1404C5F20** ppIs)
{
    char c;
    while ((c = (char)sub_00000001404C5F20(ppIs)) == ' ' || c == '\n' || c == '\r' || c == '\t')
        Take_1404CB2C0(ppIs);
}

__forceinline ParseResult_1404CB2C0 Reader_1404CB2C0::Parse(Cursor_1404C5F20** ppIs, Document_1404CB2C0* pHandler)
{
    tResult.Clear();
    ReaderScope_1404CB2C0 tScope(*this);
    SkipWhitespace_1404CB2C0(ppIs);
    if (!HasParseError())
    {
        if (Peek_1404CB2C0(ppIs) == '\0')
        {
            tResult.nCode = 1;
            tResult.nOffset = Tell_1404CB2C0(ppIs);
        }
        else
        {
            sub_00000001404CB9B0(ppIs, pHandler);
            if (!HasParseError())
            {
                SkipWhitespace_1404CB2C0(ppIs);
                if (!HasParseError() && Peek_1404CB2C0(ppIs) != '\0')
                {
                    tResult.nCode = 2;
                    tResult.nOffset = Tell_1404CB2C0(ppIs);
                }
            }
        }
    }
    return tResult;
}

// 0x00000001404CB2C0
Document_1404CB2C0* Document_1404CB2C0::sub_00000001404CB2C0(Cursor_1404C5F20** ppIs)
{
    Reader_1404CB2C0 tReader(tStack.pAllocator);
    DocumentScope_1404CB2C0 tScope(*this);
    tResult = tReader.Parse(ppIs, this);
    if (!tResult.nCode)
    {
        Value_1404CB2C0* pRoot = (Value_1404CB2C0*)(tStack.pTop -= sizeof(Value_1404CB2C0));
        if (this != pRoot)
        {
            sub_000000014005F410(this);
            *static_cast<Value_1404CB2C0*>(this) = *pRoot;
            pRoot->nFlags = 0;
        }
    }
    return this;
}
