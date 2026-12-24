// rapidjson GenericReader::ParseArray for a bounded string cursor and a GenericDocument handler: '[', whitespace,
// then values separated by commas until ']'; comments are skipped and a comma may stand in front of the ']'. StartArray and the empty EndArray(0) are inlined; errors
// set the parse result (code at +0x30, offset at +0x38).
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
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
struct Stack_1404809C0;
bool sub_00000001404809C0(Stack_1404809C0* pStack, unsigned int nCount);   // 0x00000001404809C0
struct Stack_140480CB0;
void sub_00000001404810C0(Stack_140480CB0* pStack);   // 0x00000001404810C0

struct Reader_140758A80
{
    char _unk0x00[0x30];
    int nErrorCode;                 // 0x30
    unsigned long long nErrorOffset;// 0x38

    void sub_0000000140758530(Cursor_140479FA0** ppIs, Stack_140480A50* pHandler);   // 0x0000000140758530
    __forceinline void Skip(Cursor_140479FA0** ppIs) { reinterpret_cast<Reader_1407583D0*>(this)->SkipWhitespaceAndComments(*reinterpret_cast<Stream_1407583D0*>(ppIs)); }
    void sub_0000000140758A80(Cursor_140479FA0** ppIs, Stack_140480A50* pHandler);

    bool HasParseError() const { return nErrorCode != 0; }
    void SetError(int nCode, unsigned long long nOffset) { nErrorCode = nCode; nErrorOffset = nOffset; }
};

static __forceinline Header_140480A50* Push_140758A80(decltype(Stack_140480A50::tStack)* pStack)
{
    if (pStack->pEnd - pStack->pTop < (long long)sizeof(Header_140480A50))
        sub_00000001404810C0(reinterpret_cast<Stack_140480CB0*>(pStack));
    Header_140480A50* pValue = (Header_140480A50*)pStack->pTop;
    pStack->pTop += sizeof(Header_140480A50);
    return pValue;
}
static __forceinline void Take_140758A80(Cursor_140479FA0** ppIs)
{
    Cursor_140479FA0* p = *ppIs;
    if (p->pCur != p->pEnd)
        ++p->pCur;
}
static __forceinline char Peek_140758A80(Cursor_140479FA0** ppIs)
{
    Cursor_140479FA0* p = *ppIs;
    return p->pCur != p->pEnd ? (char)*p->pCur : '\0';
}
static __forceinline unsigned long long Tell_140758A80(Cursor_140479FA0** ppIs)
{
    Cursor_140479FA0* p = *ppIs;
    return p->pCur - p->pBegin;
}
static __forceinline bool Consume_140758A80(Cursor_140479FA0** ppIs, char cExpect)
{
    if (Peek_140758A80(ppIs) == cExpect)
    {
        Take_140758A80(ppIs);
        return true;
    }
    return false;
}
// 0x1404809C0's body, inlined here for the empty array
static __forceinline bool EndArray_140758A80(Stack_140480A50* pStack, unsigned int nCount)
{
    unsigned long long nSize = (unsigned long long)nCount << 4;
    unsigned char* pTop = pStack->tStack.pTop - nSize;
    pStack->tStack.pTop = pTop;
    Header_140480A50* pHeader = (Header_140480A50*)pTop - 1;
    pHeader->nType = 4;
    pHeader->nPacked &= 0xFFFF000000000000;
    pHeader->nCapacity = nCount;
    pHeader->nCount = nCount;
    return true;
}

// 0x0000000140758A80
void Reader_140758A80::sub_0000000140758A80(Cursor_140479FA0** ppIs, Stack_140480A50* pHandler)
{
    Take_140758A80(ppIs);
    Header_140480A50* pValue = Push_140758A80(&pHandler->tStack);
    memset(pValue, 0, sizeof(Header_140480A50));
    pValue->nType = 4;
    Skip(ppIs);
    if (HasParseError())
        return;
    if (Consume_140758A80(ppIs, ']'))
    {
        EndArray_140758A80(pHandler, 0);
        return;
    }
    for (unsigned int nElements = 0;;)
    {
        sub_0000000140758530(ppIs, pHandler);
        if (HasParseError())
            return;
        ++nElements;
        Skip(ppIs);
        if (HasParseError())
            return;
        if (Consume_140758A80(ppIs, ','))
        {
            Skip(ppIs);
            if (HasParseError())
                return;
            if (Peek_140758A80(ppIs) == ']')
            {
                if (!sub_00000001404809C0(reinterpret_cast<Stack_1404809C0*>(pHandler), nElements))
                {
                    SetError(16, Tell_140758A80(ppIs));
                    return;
                }
                Take_140758A80(ppIs);
                return;
            }
        }
        else if (Consume_140758A80(ppIs, ']'))
        {
            if (!sub_00000001404809C0(reinterpret_cast<Stack_1404809C0*>(pHandler), nElements))
                SetError(16, Tell_140758A80(ppIs));
            return;
        }
        else
        {
            unsigned long long nOffset = Tell_140758A80(ppIs);
            nErrorCode = 7;
            _ReadWriteBarrier();   // the original stores the code before the offset here
            nErrorOffset = nOffset;
            return;
        }
    }
}
