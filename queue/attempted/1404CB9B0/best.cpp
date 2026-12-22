// rapidjson GenericReader::ParseValue for a bounded string cursor and a GenericDocument handler: dispatches on the
// next character; null, true and false are parsed here and pushed as values, the rest go to their own parsers.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
struct Cursor_1404C5F20 { const unsigned char* pCur; void* p8; const unsigned char* pEnd; };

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

struct Reader_1404CC210
{
    char _unk0x00[0x30];
    int nErrorCode;                 // 0x30
    unsigned long long nErrorOffset;// 0x38

    void sub_00000001404CBED0(Cursor_1404C5F20** ppIs, Stack_1404CCE80* pHandler, bool bIsKey);   // 0x00000001404CBED0
    void sub_00000001404CB9B0(Cursor_1404C5F20** ppIs, Stack_1404CCE80* pHandler);
    void ParseNull(Cursor_1404C5F20** ppIs, Stack_1404CCE80* pHandler);
    void ParseTrue(Cursor_1404C5F20** ppIs, Stack_1404CCE80* pHandler);
    void ParseFalse(Cursor_1404C5F20** ppIs, Stack_1404CCE80* pHandler);
    void sub_00000001404CC210(Cursor_1404C5F20** ppIs, Stack_1404CCE80* pHandler);   // 0x00000001404CC210
    void sub_00000001404CC4D0(Cursor_1404C5F20** ppIs, Stack_1404CCE80* pHandler);   // 0x00000001404CC4D0
    void sub_00000001404CC6C0(Cursor_1404C5F20** ppIs, Stack_1404CCE80* pHandler);   // 0x00000001404CC6C0

    bool HasParseError() const { return nErrorCode != 0; }
    void SetError(int nCode, unsigned long long nOffset) { nErrorCode = nCode; nErrorOffset = nOffset; }
};

static __forceinline Header_1404CCE80* Push_1404CB9B0(decltype(Stack_1404CCE80::tStack)* pStack)
{
    if (pStack->pEnd - pStack->pTop < (long long)sizeof(Header_1404CCE80))
        sub_00000001404CD4F0(reinterpret_cast<Stack_1404CD0E0*>(pStack));
    Header_1404CCE80* pValue = (Header_1404CCE80*)pStack->pTop;
    pStack->pTop += sizeof(Header_1404CCE80);
    return pValue;
}
static __forceinline void Take_1404CB9B0(Cursor_1404C5F20** ppIs)
{
    Cursor_1404C5F20* p = *ppIs;
    if (p->pCur != p->pEnd)
        ++p->pCur;
}
static __forceinline char Peek_1404CB9B0(Cursor_1404C5F20** ppIs)
{
    Cursor_1404C5F20* p = *ppIs;
    return p->pCur == p->pEnd ? '\0' : (char)*p->pCur;
}
static __forceinline unsigned long long Tell_1404CB9B0(Cursor_1404C5F20** ppIs)
{
    Cursor_1404C5F20* p = *ppIs;
    return p->pCur - (const unsigned char*)p->p8;
}
static __forceinline bool Consume_1404CB9B0(Cursor_1404C5F20** ppIs, char cExpect)
{
    if (Peek_1404CB9B0(ppIs) == cExpect)
    {
        Take_1404CB9B0(ppIs);
        return true;
    }
    return false;
}

__forceinline void Reader_1404CC210::ParseNull(Cursor_1404C5F20** ppIs, Stack_1404CCE80* pHandler)
{
    Take_1404CB9B0(ppIs);
    if (Consume_1404CB9B0(ppIs, 'u') && Consume_1404CB9B0(ppIs, 'l') && Consume_1404CB9B0(ppIs, 'l'))
    {
        Header_1404CCE80* pValue = Push_1404CB9B0(&pHandler->tStack);
        memset(pValue, 0, sizeof(Header_1404CCE80));
    }
    else
    {
        unsigned long long nOffset = Tell_1404CB9B0(ppIs);
        nErrorCode = 3;
        _ReadWriteBarrier();   // the original stores the code before the offset
        nErrorOffset = nOffset;
    }
}
__forceinline void Reader_1404CC210::ParseTrue(Cursor_1404C5F20** ppIs, Stack_1404CCE80* pHandler)
{
    Take_1404CB9B0(ppIs);
    if (Consume_1404CB9B0(ppIs, 'r') && Consume_1404CB9B0(ppIs, 'u') && Consume_1404CB9B0(ppIs, 'e'))
    {
        Header_1404CCE80* pValue = Push_1404CB9B0(&pHandler->tStack);
        memset(pValue, 0, sizeof(Header_1404CCE80));
        pValue->nType = 0x0A;
    }
    else
    {
        unsigned long long nOffset = Tell_1404CB9B0(ppIs);
        nErrorCode = 3;
        _ReadWriteBarrier();   // the original stores the code before the offset
        nErrorOffset = nOffset;
    }
}
__forceinline void Reader_1404CC210::ParseFalse(Cursor_1404C5F20** ppIs, Stack_1404CCE80* pHandler)
{
    Take_1404CB9B0(ppIs);
    if (Consume_1404CB9B0(ppIs, 'a') && Consume_1404CB9B0(ppIs, 'l') && Consume_1404CB9B0(ppIs, 's') && Consume_1404CB9B0(ppIs, 'e'))
    {
        Header_1404CCE80* pValue = Push_1404CB9B0(&pHandler->tStack);
        memset(pValue, 0, sizeof(Header_1404CCE80));
        pValue->nType = 9;
    }
    else
    {
        unsigned long long nOffset = Tell_1404CB9B0(ppIs);
        nErrorCode = 3;
        _ReadWriteBarrier();   // the original stores the code before the offset
        nErrorOffset = nOffset;
    }
}

// 0x00000001404CB9B0
void Reader_1404CC210::sub_00000001404CB9B0(Cursor_1404C5F20** ppIs, Stack_1404CCE80* pHandler)
{
    switch (Peek_1404CB9B0(ppIs))
    {
    case 'n': ParseNull(ppIs, pHandler); break;
    case 't': ParseTrue(ppIs, pHandler); break;
    case 'f': ParseFalse(ppIs, pHandler); break;
    case '"': sub_00000001404CBED0(ppIs, pHandler, false); break;
    case '{': sub_00000001404CC210(ppIs, pHandler); break;
    case '[': sub_00000001404CC4D0(ppIs, pHandler); break;
    default: sub_00000001404CC6C0(ppIs, pHandler); break;
    }
}
