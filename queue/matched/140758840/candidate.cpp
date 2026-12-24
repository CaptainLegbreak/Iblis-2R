// rapidjson GenericReader::ParseObject for a bounded string cursor and a GenericDocument handler: '{', whitespace,
// then "name" : value pairs separated by commas until '}'. StartObject and the empty EndObject(0) are inlined; errors
// set the parse result (code at +0x30, offset at +0x38).
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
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

struct Header_140480A50
{
    unsigned int nCount;            // 0x00
    unsigned int nCapacity;         // 0x04
    union
    {
        unsigned long long nPacked; // 0x08  low 48 bits: data
        struct
        {
            unsigned short aLow[3];
            unsigned short nType;   // 0x0E
        };
    };
};
struct Stack_140480A50
{
    char _unk0x00[0x10];
    void* pAllocator;               // 0x10
    char _unk0x18[0x08];
    struct
    {
        char _unk0x00[0x18];
        unsigned char* pTop;        // 0x38
        unsigned char* pEnd;        // 0x40
    } tStack;                       // 0x20
};
bool sub_0000000140480A50(Stack_140480A50* pStack, unsigned int nCount);   // 0x0000000140480A50
struct Stack_140480CB0;
void sub_00000001404810C0(Stack_140480CB0* pStack);   // 0x00000001404810C0

struct Reader_140758840
{
    char _unk0x00[0x30];
    int nErrorCode;                 // 0x30
    unsigned long long nErrorOffset;// 0x38

    void sub_000000014047FAA0(Cursor_140479FA0** ppIs, Stack_140480A50* pHandler, bool bIsKey);   // 0x000000014047FAA0
    void sub_0000000140758530(Cursor_140479FA0** ppIs, Stack_140480A50* pHandler);   // 0x0000000140758530
    __forceinline void Skip(Cursor_140479FA0** ppIs) { reinterpret_cast<Reader_1407583D0*>(this)->SkipWhitespaceAndComments(*reinterpret_cast<Stream_1407583D0*>(ppIs)); }
    void sub_0000000140758840(Cursor_140479FA0** ppIs, Stack_140480A50* pHandler);

    bool HasParseError() const { return nErrorCode != 0; }
    void SetError(int nCode, unsigned long long nOffset) { nErrorCode = nCode; nErrorOffset = nOffset; }
};

static __forceinline Header_140480A50* Push_140758840(decltype(Stack_140480A50::tStack)* pStack)
{
    if (pStack->pEnd - pStack->pTop < (long long)sizeof(Header_140480A50))
        sub_00000001404810C0(reinterpret_cast<Stack_140480CB0*>(pStack));
    Header_140480A50* pValue = (Header_140480A50*)pStack->pTop;
    pStack->pTop += sizeof(Header_140480A50);
    return pValue;
}
static __forceinline void Take_140758840(Cursor_140479FA0** ppIs)
{
    Cursor_140479FA0* p = *ppIs;
    if (p->pCur != p->pEnd)
        ++p->pCur;
}
static __forceinline char Peek_140758840(Cursor_140479FA0** ppIs)
{
    Cursor_140479FA0* p = *ppIs;
    return p->pCur != p->pEnd ? (char)*p->pCur : '\0';
}
static __forceinline unsigned long long Tell_140758840(Cursor_140479FA0** ppIs)
{
    Cursor_140479FA0* p = *ppIs;
    return p->pCur - p->pBegin;
}
static __forceinline bool Consume_140758840(Cursor_140479FA0** ppIs, char cExpect)
{
    if (Peek_140758840(ppIs) == cExpect)
    {
        Take_140758840(ppIs);
        return true;
    }
    return false;
}
// 0x140480A50's body, inlined here for the empty object
static __forceinline bool EndObject_140758840(Stack_140480A50* pStack, unsigned int nCount)
{
    unsigned long long nSize = (unsigned long long)nCount << 5;
    unsigned char* pTop = pStack->tStack.pTop - nSize;
    pStack->tStack.pTop = pTop;
    Header_140480A50* pHeader = (Header_140480A50*)pTop - 1;
    pHeader->nType = 3;
    pHeader->nPacked &= 0xFFFF000000000000;
    pHeader->nCapacity = nCount;
    pHeader->nCount = nCount;
    return true;
}

// 0x0000000140758840
void Reader_140758840::sub_0000000140758840(Cursor_140479FA0** ppIs, Stack_140480A50* pHandler)
{
    Take_140758840(ppIs);
    Header_140480A50* pValue = Push_140758840(&pHandler->tStack);
    memset(pValue, 0, sizeof(Header_140480A50));
    pValue->nType = 3;
    Skip(ppIs);
    if (HasParseError())
        return;
    if (Consume_140758840(ppIs, '}'))
    {
        EndObject_140758840(pHandler, 0);
        return;
    }
    for (unsigned int nMembers = 0;;)
    {
        if (Peek_140758840(ppIs) != '"')
        {
            SetError(4, Tell_140758840(ppIs));
            return;
        }
        sub_000000014047FAA0(ppIs, pHandler, true);
        if (HasParseError())
            return;
        Skip(ppIs);
        if (HasParseError())
            return;
        if (!Consume_140758840(ppIs, ':'))
        {
            SetError(5, Tell_140758840(ppIs));
            return;
        }
        Skip(ppIs);
        if (HasParseError())
            return;
        sub_0000000140758530(ppIs, pHandler);
        if (HasParseError())
            return;
        Skip(ppIs);
        if (HasParseError())
            return;
        ++nMembers;
        switch (Peek_140758840(ppIs))
        {
        case ',':
            Take_140758840(ppIs);
            Skip(ppIs);
            if (HasParseError())
                return;
            if (Peek_140758840(ppIs) == '}')
            {
                if (!sub_0000000140480A50(pHandler, nMembers))
                {
                    SetError(16, Tell_140758840(ppIs));
                    return;
                }
                Take_140758840(ppIs);
                return;
            }
            break;
        case '}':
            Take_140758840(ppIs);
            if (!sub_0000000140480A50(pHandler, nMembers))
                SetError(16, Tell_140758840(ppIs));
            return;
        default:
            SetError(6, Tell_140758840(ppIs));
            return;
        }
    }
}
