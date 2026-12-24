// rapidjson GenericDocument::ParseStream for a bounded string cursor: a reader on the stack parses one value, checks
// that nothing but comments and white space follows it, and the document takes the value over from its stack.
struct Cursor_140479FA0 { const unsigned char* pCur; const unsigned char* pBegin; const unsigned char* pEnd; };

namespace
{
// 0x0000000140479FA0
__declspec(noinline) unsigned char sub_0000000140479FA0(Cursor_140479FA0** ppCursor)
{
    Cursor_140479FA0* pCursor = *ppCursor;
    if (pCursor->pCur == pCursor->pEnd)
        return 0;
    return *pCursor->pCur;
}

struct Stream_1407583D0
{
    Cursor_140479FA0* pCursor;

    char Peek() { return sub_0000000140479FA0(&pCursor); }
    unsigned char Take()
    {
        Cursor_140479FA0* p = pCursor;
        if (p->pCur == p->pEnd)
            return 0;
        return *p->pCur++;
    }
    void Skip()
    {
        Cursor_140479FA0* p = pCursor;
        if (p->pCur != p->pEnd)
            ++p->pCur;
    }
    unsigned long long Tell() { return pCursor->pCur - pCursor->pBegin; }
};

static __forceinline char PeekAt_1407583D0(Stream_1407583D0& is)
{
    Cursor_140479FA0* p = is.pCursor;
    return p->pCur != p->pEnd ? (char)*p->pCur : '\0';
}
static __forceinline bool Consume_1407583D0(Stream_1407583D0& is, char c)
{
    if (PeekAt_1407583D0(is) == c)
    {
        is.Skip();
        return true;
    }
    return false;
}

static __forceinline void SkipWhitespace_1407583D0(Stream_1407583D0& is)
{
    char c;
    while ((c = is.Peek()) == ' ' || c == '\n' || c == '\r' || c == '\t')
        is.Skip();
}

struct Reader_1407583D0
{
    unsigned char aPad[0x30];
    int nErrorCode;
    unsigned long long nErrorOffset;

    void SkipWhitespaceAndComments(Stream_1407583D0& is);
};

// the verified body, so the caller knows what it leaves alone
// 0x00000001407583D0
__declspec(noinline) void Reader_1407583D0::SkipWhitespaceAndComments(Stream_1407583D0& is)
{
    SkipWhitespace_1407583D0(is);
    while (Consume_1407583D0(is, '/'))
    {
        if (Consume_1407583D0(is, '*'))
        {
            while (true)
            {
                if (is.Peek() == 0)
                {
                    nErrorOffset = is.Tell();
                    nErrorCode = 17;
                    return;
                }
                else if (Consume_1407583D0(is, '*'))
                {
                    if (Consume_1407583D0(is, '/'))
                        break;
                }
                else
                    is.Skip();
            }
        }
        else if (Consume_1407583D0(is, '/'))
        {
            while (is.Peek() != 0 && is.Take() != '\n')
            {
            }
        }
        else
        {
            nErrorOffset = is.Tell();
            nErrorCode = 17;
            return;
        }
        SkipWhitespace_1407583D0(is);
    }
}
}


struct Document_140758270;
struct Reader_140758840
{
    void sub_0000000140758530(Cursor_140479FA0** ppIs, struct Stack_140480A50* pHandler);   // 0x0000000140758530
};
void sub_0000000140063C80();   // 0x0000000140063C80
struct Object_140064AF0;
void sub_0000000140064AF0(Object_140064AF0* pObject);   // 0x0000000140064AF0
struct Control_140B431C0;
void sub_0000000140B437E0(Control_140B431C0* pControl, void* p);   // 0x0000000140B437E0
struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern void* g_0000000141C1BED0;   // 0x0000000141C1BED0
extern _RTL_SRWLOCK g_0000000141C1BED8;   // 0x0000000141C1BED8

// rapidjson's internal::Stack.
struct JsonStack_140758270
{
    void* pAllocator;               // 0x00
    void* pOwnAllocator;            // 0x08
    unsigned char* pStack;          // 0x10
    unsigned char* pTop;            // 0x18
    unsigned char* pEnd;            // 0x20
    unsigned long long nCapacity;   // 0x28

    __forceinline JsonStack_140758270(void* pAlloc, unsigned long long nInitial)
        : pAllocator(pAlloc), pOwnAllocator(0), pStack(0), pTop(0), pEnd(0), nCapacity(nInitial)
    {
    }
    __forceinline ~JsonStack_140758270() { sub_0000000140064AF0((Object_140064AF0*)this); }
    __forceinline void Clear() { pTop = pStack; }
    __forceinline struct Value_140758270* Pop()
    {
        pTop -= 16;
        return (struct Value_140758270*)pTop;
    }
};

// rapidjson's ParseResult.
struct Result_140758840
{
    int nCode;                      // 0x00
    unsigned long long nOffset;     // 0x08

    __forceinline Result_140758840() : nCode(0), nOffset(0) {}
    __forceinline void Set(int nNewCode, unsigned long long nNewOffset) { nCode = nNewCode; nOffset = nNewOffset; }
};

// rapidjson's GenericReader.
struct Reader_140758270
{
    JsonStack_140758270 tStack;     // 0x00
    Result_140758840 tResult;       // 0x30
    int nState;                     // 0x40

    __forceinline explicit Reader_140758270(void* pAllocator) : tStack(pAllocator, 256), nState(2) {}

    struct ClearStackOnExit
    {
        Reader_140758270& r;
        __forceinline explicit ClearStackOnExit(Reader_140758270& r_) : r(r_) {}
        __forceinline ~ClearStackOnExit() { r.tStack.Clear(); }
    };

    __forceinline bool HasParseError() const { return tResult.nCode != 0; }

    __forceinline Result_140758840 Parse(Stream_1407583D0& is, Document_140758270& tHandler)
    {
        tResult.Set(0, 0);
        ClearStackOnExit scope(*this);
        ((Reader_1407583D0*)this)->SkipWhitespaceAndComments(is);
        if (HasParseError())
            return tResult;
        if (PeekAt_1407583D0(is) == '\0')
        {
            tResult.Set(1, is.Tell());
            if (HasParseError())
                return tResult;
        }
        else
        {
            ((Reader_140758840*)this)->sub_0000000140758530(&is.pCursor, (struct Stack_140480A50*)&tHandler);
            if (HasParseError())
                return tResult;
            ((Reader_1407583D0*)this)->SkipWhitespaceAndComments(is);
            if (HasParseError())
                return tResult;
            if (PeekAt_1407583D0(is) != '\0')
            {
                tResult.Set(2, is.Tell());
                if (HasParseError())
                    return tResult;
            }
        }
        return tResult;
    }
};

// rapidjson's GenericValue: 16 bytes, the type flags in the last two.
struct Value_140758270
{
    union
    {
        unsigned char aBytes[16];
        struct
        {
            unsigned short aLow[7];
            unsigned short nFlags;  // 0x0E
        };
        struct
        {
            unsigned long long n0, n1;
        };
    };
};

// rapidjson's GenericDocument.
struct Document_140758270
{
    Value_140758270 tValue;         // 0x00
    void* pAllocator;               // 0x10
    void* pOwnAllocator;            // 0x18
    JsonStack_140758270 tStack;     // 0x20
    Result_140758840 tResult;       // 0x50

    struct ClearStackOnExit
    {
        Document_140758270& d;
        __forceinline explicit ClearStackOnExit(Document_140758270& d_) : d(d_) {}
        __forceinline ~ClearStackOnExit() { d.ClearStack(); }
    };
    __forceinline void ClearStack()
    {
        tStack.Clear();
        if (tStack.pTop == tStack.pStack)
        {
            unsigned char* p = tStack.pStack;
            AcquireSRWLockExclusive(&g_0000000141C1BED8);
            sub_0000000140B437E0((Control_140B431C0*)g_0000000141C1BED0, p);
            ReleaseSRWLockExclusive(&g_0000000141C1BED8);
            // start, top and end
            for (int i = 0; i < 3; ++i)
                (&tStack.pStack)[i] = 0;
        }
    }
    __forceinline void Take(Value_140758270& tFrom)
    {
        if (&tValue != &tFrom)
        {
            ((void (*)(Value_140758270*))&sub_0000000140063C80)(&tValue);
            tValue = tFrom;
            tFrom.nFlags = 0;
        }
    }
};

// 0x0000000140758270
Document_140758270& sub_0000000140758270(Document_140758270& tDocument, Stream_1407583D0& is)
{
    Reader_140758270 tReader(tDocument.tStack.pAllocator);
    Document_140758270::ClearStackOnExit scope(tDocument);
    tDocument.tResult = tReader.Parse(is, tDocument);
    if (!tDocument.tResult.nCode)
    {
        tDocument.Take(*tDocument.tStack.Pop());
    }
    return tDocument;
}
