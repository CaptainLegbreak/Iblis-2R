// rapidjson GenericDocument::ParseStream for a bounded string cursor: a reader on the stack parses one value, checks
// that nothing but comments and white space follows it, and the document takes the value over from its stack.
struct Cursor_1404C5F20 { const unsigned char* pCur; const unsigned char* pBegin; const unsigned char* pEnd; };

namespace
{
// 0x00000001404C5F20
__declspec(noinline) unsigned char sub_00000001404C5F20(Cursor_1404C5F20** ppCursor)
{
    Cursor_1404C5F20* pCursor = *ppCursor;
    if (pCursor->pCur == pCursor->pEnd)
        return 0;
    return *pCursor->pCur;
}

struct Stream_1407C9110
{
    Cursor_1404C5F20* pCursor;

    char Peek() { return sub_00000001404C5F20(&pCursor); }
    unsigned char Take()
    {
        Cursor_1404C5F20* p = pCursor;
        if (p->pCur == p->pEnd)
            return 0;
        return *p->pCur++;
    }
    void Skip()
    {
        Cursor_1404C5F20* p = pCursor;
        if (p->pCur != p->pEnd)
            ++p->pCur;
    }
    unsigned long long Tell() { return pCursor->pCur - pCursor->pBegin; }
};

static __forceinline char PeekAt_1407C9110(Stream_1407C9110& is)
{
    Cursor_1404C5F20* p = is.pCursor;
    return p->pCur != p->pEnd ? (char)*p->pCur : '\0';
}
static __forceinline bool Consume_1407C9110(Stream_1407C9110& is, char c)
{
    if (PeekAt_1407C9110(is) == c)
    {
        is.Skip();
        return true;
    }
    return false;
}

static __forceinline void SkipWhitespace_1407C9110(Stream_1407C9110& is)
{
    char c;
    while ((c = is.Peek()) == ' ' || c == '\n' || c == '\r' || c == '\t')
        is.Skip();
}

struct Reader_1407C9110
{
    unsigned char aPad[0x30];
    int nErrorCode;
    unsigned long long nErrorOffset;

    void SkipWhitespaceAndComments(Stream_1407C9110& is);
};

// the verified body, so the caller knows what it leaves alone
// 0x00000001407C9110
__declspec(noinline) void Reader_1407C9110::SkipWhitespaceAndComments(Stream_1407C9110& is)
{
    SkipWhitespace_1407C9110(is);
    while (Consume_1407C9110(is, '/'))
    {
        if (Consume_1407C9110(is, '*'))
        {
            while (true)
            {
                if (is.Peek() == 0)
                {
                    nErrorOffset = is.Tell();
                    nErrorCode = 17;
                    return;
                }
                else if (Consume_1407C9110(is, '*'))
                {
                    if (Consume_1407C9110(is, '/'))
                        break;
                }
                else
                    is.Skip();
            }
        }
        else if (Consume_1407C9110(is, '/'))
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
        SkipWhitespace_1407C9110(is);
    }
}
}


struct Document_1407C8FB0;
struct Reader_1407C9580
{
    void sub_00000001407C9270(Cursor_1404C5F20** ppIs, struct Stack_1404CCE80* pHandler);   // 0x00000001407C9270
};
void sub_000000014005F410();   // 0x000000014005F410
struct Object_14006A120;
void sub_000000014006A120(Object_14006A120* pObject);   // 0x000000014006A120
struct Control_140BBD210;
void sub_0000000140BBDAF0(Control_140BBD210* pControl, void* p);   // 0x0000000140BBDAF0
struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern void* g_0000000141D0B0F0;   // 0x0000000141D0B0F0
extern _RTL_SRWLOCK g_0000000141D0B0F8;   // 0x0000000141D0B0F8

// rapidjson's internal::Stack.
struct JsonStack_1407C8FB0
{
    void* pAllocator;               // 0x00
    void* pOwnAllocator;            // 0x08
    unsigned char* pStack;          // 0x10
    unsigned char* pTop;            // 0x18
    unsigned char* pEnd;            // 0x20
    unsigned long long nCapacity;   // 0x28

    __forceinline JsonStack_1407C8FB0(void* pAlloc, unsigned long long nInitial)
        : pAllocator(pAlloc), pOwnAllocator(0), pStack(0), pTop(0), pEnd(0), nCapacity(nInitial)
    {
    }
    __forceinline ~JsonStack_1407C8FB0() { sub_000000014006A120((Object_14006A120*)this); }
    __forceinline void Clear() { pTop = pStack; }
    __forceinline struct Value_1407C8FB0* Pop()
    {
        pTop -= 16;
        return (struct Value_1407C8FB0*)pTop;
    }
};

// rapidjson's ParseResult.
struct Result_1407C9580
{
    int nCode;                      // 0x00
    unsigned long long nOffset;     // 0x08

    __forceinline Result_1407C9580() : nCode(0), nOffset(0) {}
    __forceinline void Set(int nNewCode, unsigned long long nNewOffset) { nCode = nNewCode; nOffset = nNewOffset; }
};

// rapidjson's GenericReader.
struct Reader_1407C8FB0
{
    JsonStack_1407C8FB0 tStack;     // 0x00
    Result_1407C9580 tResult;       // 0x30
    int nState;                     // 0x40

    __forceinline explicit Reader_1407C8FB0(void* pAllocator) : tStack(pAllocator, 256), nState(2) {}

    struct ClearStackOnExit
    {
        Reader_1407C8FB0& r;
        __forceinline explicit ClearStackOnExit(Reader_1407C8FB0& r_) : r(r_) {}
        __forceinline ~ClearStackOnExit() { r.tStack.Clear(); }
    };

    __forceinline bool HasParseError() const { return tResult.nCode != 0; }

    __forceinline Result_1407C9580 Parse(Stream_1407C9110& is, Document_1407C8FB0& tHandler)
    {
        tResult.Set(0, 0);
        ClearStackOnExit scope(*this);
        ((Reader_1407C9110*)this)->SkipWhitespaceAndComments(is);
        if (HasParseError())
            return tResult;
        if (PeekAt_1407C9110(is) == '\0')
        {
            tResult.Set(1, is.Tell());
            if (HasParseError())
                return tResult;
        }
        else
        {
            ((Reader_1407C9580*)this)->sub_00000001407C9270(&is.pCursor, (struct Stack_1404CCE80*)&tHandler);
            if (HasParseError())
                return tResult;
            ((Reader_1407C9110*)this)->SkipWhitespaceAndComments(is);
            if (HasParseError())
                return tResult;
            if (PeekAt_1407C9110(is) != '\0')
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
struct Value_1407C8FB0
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
struct Document_1407C8FB0
{
    Value_1407C8FB0 tValue;         // 0x00
    void* pAllocator;               // 0x10
    void* pOwnAllocator;            // 0x18
    JsonStack_1407C8FB0 tStack;     // 0x20
    Result_1407C9580 tResult;       // 0x50

    struct ClearStackOnExit
    {
        Document_1407C8FB0& d;
        __forceinline explicit ClearStackOnExit(Document_1407C8FB0& d_) : d(d_) {}
        __forceinline ~ClearStackOnExit() { d.ClearStack(); }
    };
    __forceinline void ClearStack()
    {
        tStack.Clear();
        if (tStack.pTop == tStack.pStack)
        {
            unsigned char* p = tStack.pStack;
            AcquireSRWLockExclusive(&g_0000000141D0B0F8);
            sub_0000000140BBDAF0((Control_140BBD210*)g_0000000141D0B0F0, p);
            ReleaseSRWLockExclusive(&g_0000000141D0B0F8);
            // start, top and end
            for (int i = 0; i < 3; ++i)
                (&tStack.pStack)[i] = 0;
        }
    }
    __forceinline void Take(Value_1407C8FB0& tFrom)
    {
        if (&tValue != &tFrom)
        {
            ((void (*)(Value_1407C8FB0*))&sub_000000014005F410)(&tValue);
            tValue = tFrom;
            tFrom.nFlags = 0;
        }
    }
};

// 0x00000001407C8FB0
Document_1407C8FB0& sub_00000001407C8FB0(Document_1407C8FB0& tDocument, Stream_1407C9110& is)
{
    Reader_1407C8FB0 tReader(tDocument.tStack.pAllocator);
    Document_1407C8FB0::ClearStackOnExit scope(tDocument);
    tDocument.tResult = tReader.Parse(is, tDocument);
    if (!tDocument.tResult.nCode)
    {
        tDocument.Take(*tDocument.tStack.Pop());
    }
    return tDocument;
}
