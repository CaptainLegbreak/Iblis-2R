// rapidjson GenericReader::ParseObject for a bounded string cursor and a GenericDocument handler: '{', whitespace,
// then "name" : value pairs separated by commas until '}'. StartObject and the empty EndObject(0) are inlined; errors
// set the parse result (code at +0x30, offset at +0x38).
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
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

struct Header_1404CCE80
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
struct Stack_1404CCE80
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
bool sub_00000001404CCE80(Stack_1404CCE80* pStack, unsigned int nCount);   // 0x00000001404CCE80
struct Stack_1404CD0E0;
void sub_00000001404CD4F0(Stack_1404CD0E0* pStack);   // 0x00000001404CD4F0

struct Reader_1407C9580
{
    char _unk0x00[0x30];
    int nErrorCode;                 // 0x30
    unsigned long long nErrorOffset;// 0x38

    void sub_00000001404CBED0(Cursor_1404C5F20** ppIs, Stack_1404CCE80* pHandler, bool bIsKey);   // 0x00000001404CBED0
    void sub_00000001407C9270(Cursor_1404C5F20** ppIs, Stack_1404CCE80* pHandler);   // 0x00000001407C9270
    __forceinline void Skip(Cursor_1404C5F20** ppIs) { reinterpret_cast<Reader_1407C9110*>(this)->SkipWhitespaceAndComments(*reinterpret_cast<Stream_1407C9110*>(ppIs)); }
    void sub_00000001407C9580(Cursor_1404C5F20** ppIs, Stack_1404CCE80* pHandler);

    bool HasParseError() const { return nErrorCode != 0; }
    void SetError(int nCode, unsigned long long nOffset) { nErrorCode = nCode; nErrorOffset = nOffset; }
};

static __forceinline Header_1404CCE80* Push_1407C9580(decltype(Stack_1404CCE80::tStack)* pStack)
{
    if (pStack->pEnd - pStack->pTop < (long long)sizeof(Header_1404CCE80))
        sub_00000001404CD4F0(reinterpret_cast<Stack_1404CD0E0*>(pStack));
    Header_1404CCE80* pValue = (Header_1404CCE80*)pStack->pTop;
    pStack->pTop += sizeof(Header_1404CCE80);
    return pValue;
}
static __forceinline void Take_1407C9580(Cursor_1404C5F20** ppIs)
{
    Cursor_1404C5F20* p = *ppIs;
    if (p->pCur != p->pEnd)
        ++p->pCur;
}
static __forceinline char Peek_1407C9580(Cursor_1404C5F20** ppIs)
{
    Cursor_1404C5F20* p = *ppIs;
    return p->pCur != p->pEnd ? (char)*p->pCur : '\0';
}
static __forceinline unsigned long long Tell_1407C9580(Cursor_1404C5F20** ppIs)
{
    Cursor_1404C5F20* p = *ppIs;
    return p->pCur - p->pBegin;
}
static __forceinline bool Consume_1407C9580(Cursor_1404C5F20** ppIs, char cExpect)
{
    if (Peek_1407C9580(ppIs) == cExpect)
    {
        Take_1407C9580(ppIs);
        return true;
    }
    return false;
}
// 0x1404CCE80's body, inlined here for the empty object
static __forceinline bool EndObject_1407C9580(Stack_1404CCE80* pStack, unsigned int nCount)
{
    unsigned long long nSize = (unsigned long long)nCount << 5;
    unsigned char* pTop = pStack->tStack.pTop - nSize;
    pStack->tStack.pTop = pTop;
    Header_1404CCE80* pHeader = (Header_1404CCE80*)pTop - 1;
    pHeader->nType = 3;
    pHeader->nPacked &= 0xFFFF000000000000;
    pHeader->nCapacity = nCount;
    pHeader->nCount = nCount;
    return true;
}

// 0x00000001407C9580
void Reader_1407C9580::sub_00000001407C9580(Cursor_1404C5F20** ppIs, Stack_1404CCE80* pHandler)
{
    Take_1407C9580(ppIs);
    Header_1404CCE80* pValue = Push_1407C9580(&pHandler->tStack);
    memset(pValue, 0, sizeof(Header_1404CCE80));
    pValue->nType = 3;
    Skip(ppIs);
    if (HasParseError())
        return;
    if (Consume_1407C9580(ppIs, '}'))
    {
        EndObject_1407C9580(pHandler, 0);
        return;
    }
    for (unsigned int nMembers = 0;;)
    {
        if (Peek_1407C9580(ppIs) != '"')
        {
            SetError(4, Tell_1407C9580(ppIs));
            return;
        }
        sub_00000001404CBED0(ppIs, pHandler, true);
        if (HasParseError())
            return;
        Skip(ppIs);
        if (HasParseError())
            return;
        if (!Consume_1407C9580(ppIs, ':'))
        {
            SetError(5, Tell_1407C9580(ppIs));
            return;
        }
        Skip(ppIs);
        if (HasParseError())
            return;
        sub_00000001407C9270(ppIs, pHandler);
        if (HasParseError())
            return;
        Skip(ppIs);
        if (HasParseError())
            return;
        ++nMembers;
        switch (Peek_1407C9580(ppIs))
        {
        case ',':
            Take_1407C9580(ppIs);
            Skip(ppIs);
            if (HasParseError())
                return;
            if (Peek_1407C9580(ppIs) == '}')
            {
                if (!sub_00000001404CCE80(pHandler, nMembers))
                {
                    SetError(16, Tell_1407C9580(ppIs));
                    return;
                }
                Take_1407C9580(ppIs);
                return;
            }
            break;
        case '}':
            Take_1407C9580(ppIs);
            if (!sub_00000001404CCE80(pHandler, nMembers))
                SetError(16, Tell_1407C9580(ppIs));
            return;
        default:
            SetError(6, Tell_1407C9580(ppIs));
            return;
        }
    }
}
