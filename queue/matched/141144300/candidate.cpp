// rapidjson GenericReader::ParseArray for a bounded string cursor and a GenericDocument handler: '[', whitespace,
// then values separated by commas until ']'. StartArray and the empty EndArray(0) are inlined; errors
// set the parse result (code at +0x30, offset at +0x38).
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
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
struct Stack_0000000141144D70;
bool sub_0000000141144D70(Stack_0000000141144D70* pStack, unsigned int nCount);   // 0x0000000141144D70
struct LevelStack
{
    void ExpandLevels();   // 0x0000000140097AA0
};

struct Reader_141144300
{
    char _unk0x00[0x30];
    int nErrorCode;                 // 0x30
    unsigned long long nErrorOffset;// 0x38

    void sub_00000001411439D0(Cursor_1404C5F20** ppIs, Stack_1404CCE80* pHandler);   // 0x00000001411439D0
    void sub_0000000141144300(Cursor_1404C5F20** ppIs, Stack_1404CCE80* pHandler);

    bool HasParseError() const { return nErrorCode != 0; }
    void SetError(int nCode, unsigned long long nOffset) { nErrorCode = nCode; nErrorOffset = nOffset; }
};

static __forceinline Header_1404CCE80* Push_141144300(decltype(Stack_1404CCE80::tStack)* pStack)
{
    if (pStack->pEnd - pStack->pTop < (long long)sizeof(Header_1404CCE80))
        reinterpret_cast<LevelStack*>(pStack)->ExpandLevels();
    Header_1404CCE80* pValue = (Header_1404CCE80*)pStack->pTop;
    pStack->pTop += sizeof(Header_1404CCE80);
    return pValue;
}
static __forceinline void Take_141144300(Cursor_1404C5F20** ppIs)
{
    Cursor_1404C5F20* p = *ppIs;
    if (p->pCur != p->pEnd)
        ++p->pCur;
}
static __forceinline char Peek_141144300(Cursor_1404C5F20** ppIs)
{
    Cursor_1404C5F20* p = *ppIs;
    return p->pCur != p->pEnd ? (char)*p->pCur : '\0';
}
static __forceinline unsigned long long Tell_141144300(Cursor_1404C5F20** ppIs)
{
    Cursor_1404C5F20* p = *ppIs;
    return p->pCur - (const unsigned char*)p->p8;
}
static __forceinline bool Consume_141144300(Cursor_1404C5F20** ppIs, char cExpect)
{
    if (Peek_141144300(ppIs) == cExpect)
    {
        Take_141144300(ppIs);
        return true;
    }
    return false;
}
static __forceinline void SkipWhitespace_141144300(Cursor_1404C5F20** ppIs)
{
    char c;
    while ((c = (char)sub_00000001404C5F20(ppIs)) == ' ' || c == '\n' || c == '\r' || c == '\t')
        Take_141144300(ppIs);
}

// 0x141144D70's body, inlined here for the empty array
static __forceinline bool EndArray_141144300(Stack_1404CCE80* pStack, unsigned int nCount)
{
    unsigned long long nSize = (unsigned long long)nCount << 4;
    unsigned char* pTop = pStack->tStack.pTop - nSize;
    pStack->tStack.pTop = pTop;
    Header_1404CCE80* pHeader = (Header_1404CCE80*)pTop - 1;
    pHeader->nType = 4;
    pHeader->nPacked &= 0xFFFF000000000000;
    pHeader->nCapacity = nCount;
    pHeader->nCount = nCount;
    return true;
}

// 0x0000000141144300
void Reader_141144300::sub_0000000141144300(Cursor_1404C5F20** ppIs, Stack_1404CCE80* pHandler)
{
    Take_141144300(ppIs);
    Header_1404CCE80* pValue = Push_141144300(&pHandler->tStack);
    memset(pValue, 0, sizeof(Header_1404CCE80));
    pValue->nType = 4;
    SkipWhitespace_141144300(ppIs);
    if (HasParseError())
        return;
    if (Consume_141144300(ppIs, ']'))
    {
        EndArray_141144300(pHandler, 0);
        return;
    }
    for (unsigned int nElements = 0;;)
    {
        sub_00000001411439D0(ppIs, pHandler);
        if (HasParseError())
            return;
        ++nElements;
        SkipWhitespace_141144300(ppIs);
        if (HasParseError())
            return;
        if (Consume_141144300(ppIs, ','))
        {
            SkipWhitespace_141144300(ppIs);
            if (HasParseError())
                return;
        }
        else if (Consume_141144300(ppIs, ']'))
        {
            if (!sub_0000000141144D70(reinterpret_cast<Stack_0000000141144D70*>(pHandler), nElements))
                SetError(16, Tell_141144300(ppIs));
            return;
        }
        else
        {
            unsigned long long nOffset = Tell_141144300(ppIs);
            nErrorCode = 7;
            _ReadWriteBarrier();   // the original stores the code before the offset here
            nErrorOffset = nOffset;
            return;
        }
    }
}
