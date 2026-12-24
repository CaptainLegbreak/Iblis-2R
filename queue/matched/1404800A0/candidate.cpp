// rapidjson GenericReader::ParseArray for a bounded string cursor and a GenericDocument handler: '[', whitespace,
// then values separated by commas until ']'. StartArray and the empty EndArray(0) are inlined; errors
// set the parse result (code at +0x30, offset at +0x38).
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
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
struct Stack_1404809C0;
bool sub_00000001404809C0(Stack_1404809C0* pStack, unsigned int nCount);   // 0x00000001404809C0
struct Stack_140480CB0;
void sub_00000001404810C0(Stack_140480CB0* pStack);   // 0x00000001404810C0

struct Reader_1404800A0
{
    char _unk0x00[0x30];
    int nErrorCode;                 // 0x30
    unsigned long long nErrorOffset;// 0x38

    void sub_000000014047F580(Cursor_140479FA0** ppIs, Stack_140480A50* pHandler);   // 0x000000014047F580
    void sub_00000001404800A0(Cursor_140479FA0** ppIs, Stack_140480A50* pHandler);

    bool HasParseError() const { return nErrorCode != 0; }
    void SetError(int nCode, unsigned long long nOffset) { nErrorCode = nCode; nErrorOffset = nOffset; }
};

static __forceinline Header_140480A50* Push_1404800A0(decltype(Stack_140480A50::tStack)* pStack)
{
    if (pStack->pEnd - pStack->pTop < (long long)sizeof(Header_140480A50))
        sub_00000001404810C0(reinterpret_cast<Stack_140480CB0*>(pStack));
    Header_140480A50* pValue = (Header_140480A50*)pStack->pTop;
    pStack->pTop += sizeof(Header_140480A50);
    return pValue;
}
static __forceinline void Take_1404800A0(Cursor_140479FA0** ppIs)
{
    Cursor_140479FA0* p = *ppIs;
    if (p->pCur != p->pEnd)
        ++p->pCur;
}
static __forceinline char Peek_1404800A0(Cursor_140479FA0** ppIs)
{
    Cursor_140479FA0* p = *ppIs;
    return p->pCur != p->pEnd ? (char)*p->pCur : '\0';
}
static __forceinline unsigned long long Tell_1404800A0(Cursor_140479FA0** ppIs)
{
    Cursor_140479FA0* p = *ppIs;
    return p->pCur - (const unsigned char*)p->p8;
}
static __forceinline bool Consume_1404800A0(Cursor_140479FA0** ppIs, char cExpect)
{
    if (Peek_1404800A0(ppIs) == cExpect)
    {
        Take_1404800A0(ppIs);
        return true;
    }
    return false;
}
static __forceinline void SkipWhitespace_1404800A0(Cursor_140479FA0** ppIs)
{
    char c;
    while ((c = (char)sub_0000000140479FA0(ppIs)) == ' ' || c == '\n' || c == '\r' || c == '\t')
        Take_1404800A0(ppIs);
}

// 0x1404809C0's body, inlined here for the empty array
static __forceinline bool EndArray_1404800A0(Stack_140480A50* pStack, unsigned int nCount)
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

// 0x00000001404800A0
void Reader_1404800A0::sub_00000001404800A0(Cursor_140479FA0** ppIs, Stack_140480A50* pHandler)
{
    Take_1404800A0(ppIs);
    Header_140480A50* pValue = Push_1404800A0(&pHandler->tStack);
    memset(pValue, 0, sizeof(Header_140480A50));
    pValue->nType = 4;
    SkipWhitespace_1404800A0(ppIs);
    if (HasParseError())
        return;
    if (Consume_1404800A0(ppIs, ']'))
    {
        EndArray_1404800A0(pHandler, 0);
        return;
    }
    for (unsigned int nElements = 0;;)
    {
        sub_000000014047F580(ppIs, pHandler);
        if (HasParseError())
            return;
        ++nElements;
        SkipWhitespace_1404800A0(ppIs);
        if (HasParseError())
            return;
        if (Consume_1404800A0(ppIs, ','))
        {
            SkipWhitespace_1404800A0(ppIs);
            if (HasParseError())
                return;
        }
        else if (Consume_1404800A0(ppIs, ']'))
        {
            if (!sub_00000001404809C0(reinterpret_cast<Stack_1404809C0*>(pHandler), nElements))
                SetError(16, Tell_1404800A0(ppIs));
            return;
        }
        else
        {
            unsigned long long nOffset = Tell_1404800A0(ppIs);
            nErrorCode = 7;
            _ReadWriteBarrier();   // the original stores the code before the offset here
            nErrorOffset = nOffset;
            return;
        }
    }
}
