// rapidjson GenericReader::ParseObject for a bounded string cursor and a GenericDocument handler: '{', whitespace,
// then "name" : value pairs separated by commas until '}'. StartObject and the empty EndObject(0) are inlined; errors
// set the parse result (code at +0x30, offset at +0x38).
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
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

struct Header_141144E00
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
struct Stack_0000000141144E00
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
bool sub_0000000141144E00(Stack_0000000141144E00* pStack, unsigned int nCount);   // 0x0000000141144E00
struct LevelStack
{
    void ExpandLevels();   // 0x0000000140097AA0
};

struct Reader_141144040
{
    char _unk0x00[0x30];
    int nErrorCode;                 // 0x30
    unsigned long long nErrorOffset;// 0x38

    void sub_0000000141143CE0(Cursor_1404C5F20** ppIs, Stack_0000000141144E00* pHandler, bool bIsKey);   // 0x0000000141143CE0
    void sub_00000001411439D0(Cursor_1404C5F20** ppIs, Stack_0000000141144E00* pHandler);   // 0x00000001411439D0
    void sub_0000000141144040(Cursor_1404C5F20** ppIs, Stack_0000000141144E00* pHandler);

    bool HasParseError() const { return nErrorCode != 0; }
    void SetError(int nCode, unsigned long long nOffset) { nErrorCode = nCode; nErrorOffset = nOffset; }
};

static __forceinline Header_141144E00* Push_141144040(decltype(Stack_0000000141144E00::tStack)* pStack)
{
    if (pStack->pEnd - pStack->pTop < (long long)sizeof(Header_141144E00))
        reinterpret_cast<LevelStack*>(pStack)->ExpandLevels();
    Header_141144E00* pValue = (Header_141144E00*)pStack->pTop;
    pStack->pTop += sizeof(Header_141144E00);
    return pValue;
}
static __forceinline void Take_141144040(Cursor_1404C5F20** ppIs)
{
    Cursor_1404C5F20* p = *ppIs;
    if (p->pCur != p->pEnd)
        ++p->pCur;
}
static __forceinline char Peek_141144040(Cursor_1404C5F20** ppIs)
{
    Cursor_1404C5F20* p = *ppIs;
    return p->pCur != p->pEnd ? (char)*p->pCur : '\0';
}
static __forceinline unsigned long long Tell_141144040(Cursor_1404C5F20** ppIs)
{
    Cursor_1404C5F20* p = *ppIs;
    return p->pCur - (const unsigned char*)p->p8;
}
static __forceinline bool Consume_141144040(Cursor_1404C5F20** ppIs, char cExpect)
{
    if (Peek_141144040(ppIs) == cExpect)
    {
        Take_141144040(ppIs);
        return true;
    }
    return false;
}
static __forceinline void SkipWhitespace_141144040(Cursor_1404C5F20** ppIs)
{
    char c;
    while ((c = (char)sub_00000001404C5F20(ppIs)) == ' ' || c == '\n' || c == '\r' || c == '\t')
        Take_141144040(ppIs);
}

// 0x141144E00's body, inlined here for the empty object
static __forceinline bool EndObject_141144040(Stack_0000000141144E00* pStack, unsigned int nCount)
{
    unsigned long long nSize = (unsigned long long)nCount << 5;
    unsigned char* pTop = pStack->tStack.pTop - nSize;
    pStack->tStack.pTop = pTop;
    Header_141144E00* pHeader = (Header_141144E00*)pTop - 1;
    pHeader->nType = 3;
    pHeader->nPacked &= 0xFFFF000000000000;
    pHeader->nCapacity = nCount;
    pHeader->nCount = nCount;
    return true;
}

// 0x0000000141144040
void Reader_141144040::sub_0000000141144040(Cursor_1404C5F20** ppIs, Stack_0000000141144E00* pHandler)
{
    Take_141144040(ppIs);
    Header_141144E00* pValue = Push_141144040(&pHandler->tStack);
    memset(pValue, 0, sizeof(Header_141144E00));
    pValue->nType = 3;
    SkipWhitespace_141144040(ppIs);
    if (HasParseError())
        return;
    if (Consume_141144040(ppIs, '}'))
    {
        EndObject_141144040(pHandler, 0);
        return;
    }
    for (unsigned int nMembers = 0;;)
    {
        if (Peek_141144040(ppIs) != '"')
        {
            SetError(4, Tell_141144040(ppIs));
            return;
        }
        sub_0000000141143CE0(ppIs, pHandler, true);
        if (HasParseError())
            return;
        SkipWhitespace_141144040(ppIs);
        if (HasParseError())
            return;
        if (!Consume_141144040(ppIs, ':'))
        {
            SetError(5, Tell_141144040(ppIs));
            return;
        }
        SkipWhitespace_141144040(ppIs);
        if (HasParseError())
            return;
        sub_00000001411439D0(ppIs, pHandler);
        if (HasParseError())
            return;
        SkipWhitespace_141144040(ppIs);
        if (HasParseError())
            return;
        ++nMembers;
        switch (Peek_141144040(ppIs))
        {
        case ',':
            Take_141144040(ppIs);
            SkipWhitespace_141144040(ppIs);
            if (HasParseError())
                return;
            break;
        case '}':
            Take_141144040(ppIs);
            if (!sub_0000000141144E00(pHandler, nMembers))
                SetError(16, Tell_141144040(ppIs));
            return;
        default:
            SetError(6, Tell_141144040(ppIs));
            return;
        }
    }
}
