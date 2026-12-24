// rapidjson GenericReader::ParseObject for a bounded string cursor and a GenericDocument handler: '{', whitespace,
// then "name" : value pairs separated by commas until '}'. StartObject and the empty EndObject(0) are inlined; errors
// set the parse result (code at +0x30, offset at +0x38).
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
struct Cursor_140479FA0 { const unsigned char* pCur; void* p8; const unsigned char* pEnd; };
// the verified body, so the caller knows what it clobbers
// 0x0000000140479FA0
static __declspec(noinline) unsigned char sub_0000000140479FA0(Cursor_140479FA0** ppCursor)
{
    Cursor_140479FA0* pCursor = *ppCursor;
    if (pCursor->pCur == pCursor->pEnd)
        return 0;
    return *pCursor->pCur;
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

struct Reader_14047FDE0
{
    char _unk0x00[0x30];
    int nErrorCode;                 // 0x30
    unsigned long long nErrorOffset;// 0x38

    void sub_000000014047FAA0(Cursor_140479FA0** ppIs, Stack_140480A50* pHandler, bool bIsKey);   // 0x000000014047FAA0
    void sub_000000014047F580(Cursor_140479FA0** ppIs, Stack_140480A50* pHandler);   // 0x000000014047F580
    void sub_000000014047FDE0(Cursor_140479FA0** ppIs, Stack_140480A50* pHandler);

    bool HasParseError() const { return nErrorCode != 0; }
    void SetError(int nCode, unsigned long long nOffset) { nErrorCode = nCode; nErrorOffset = nOffset; }
};

static __forceinline Header_140480A50* Push_14047FDE0(decltype(Stack_140480A50::tStack)* pStack)
{
    if (pStack->pEnd - pStack->pTop < (long long)sizeof(Header_140480A50))
        sub_00000001404810C0(reinterpret_cast<Stack_140480CB0*>(pStack));
    Header_140480A50* pValue = (Header_140480A50*)pStack->pTop;
    pStack->pTop += sizeof(Header_140480A50);
    return pValue;
}
static __forceinline void Take_14047FDE0(Cursor_140479FA0** ppIs)
{
    Cursor_140479FA0* p = *ppIs;
    if (p->pCur != p->pEnd)
        ++p->pCur;
}
static __forceinline char Peek_14047FDE0(Cursor_140479FA0** ppIs)
{
    Cursor_140479FA0* p = *ppIs;
    return p->pCur != p->pEnd ? (char)*p->pCur : '\0';
}
static __forceinline unsigned long long Tell_14047FDE0(Cursor_140479FA0** ppIs)
{
    Cursor_140479FA0* p = *ppIs;
    return p->pCur - (const unsigned char*)p->p8;
}
static __forceinline bool Consume_14047FDE0(Cursor_140479FA0** ppIs, char cExpect)
{
    if (Peek_14047FDE0(ppIs) == cExpect)
    {
        Take_14047FDE0(ppIs);
        return true;
    }
    return false;
}
static __forceinline void SkipWhitespace_14047FDE0(Cursor_140479FA0** ppIs)
{
    char c;
    while ((c = (char)sub_0000000140479FA0(ppIs)) == ' ' || c == '\n' || c == '\r' || c == '\t')
        Take_14047FDE0(ppIs);
}

// 0x140480A50's body, inlined here for the empty object
static __forceinline bool EndObject_14047FDE0(Stack_140480A50* pStack, unsigned int nCount)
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

// 0x000000014047FDE0
void Reader_14047FDE0::sub_000000014047FDE0(Cursor_140479FA0** ppIs, Stack_140480A50* pHandler)
{
    Take_14047FDE0(ppIs);
    Header_140480A50* pValue = Push_14047FDE0(&pHandler->tStack);
    memset(pValue, 0, sizeof(Header_140480A50));
    pValue->nType = 3;
    SkipWhitespace_14047FDE0(ppIs);
    if (HasParseError())
        return;
    if (Consume_14047FDE0(ppIs, '}'))
    {
        EndObject_14047FDE0(pHandler, 0);
        return;
    }
    for (unsigned int nMembers = 0;;)
    {
        if (Peek_14047FDE0(ppIs) != '"')
        {
            SetError(4, Tell_14047FDE0(ppIs));
            return;
        }
        sub_000000014047FAA0(ppIs, pHandler, true);
        if (HasParseError())
            return;
        SkipWhitespace_14047FDE0(ppIs);
        if (HasParseError())
            return;
        if (!Consume_14047FDE0(ppIs, ':'))
        {
            SetError(5, Tell_14047FDE0(ppIs));
            return;
        }
        SkipWhitespace_14047FDE0(ppIs);
        if (HasParseError())
            return;
        sub_000000014047F580(ppIs, pHandler);
        if (HasParseError())
            return;
        SkipWhitespace_14047FDE0(ppIs);
        if (HasParseError())
            return;
        ++nMembers;
        switch (Peek_14047FDE0(ppIs))
        {
        case ',':
            Take_14047FDE0(ppIs);
            SkipWhitespace_14047FDE0(ppIs);
            if (HasParseError())
                return;
            break;
        case '}':
            Take_14047FDE0(ppIs);
            if (!sub_0000000140480A50(pHandler, nMembers))
                SetError(16, Tell_14047FDE0(ppIs));
            return;
        default:
            SetError(6, Tell_14047FDE0(ppIs));
            return;
        }
    }
}
