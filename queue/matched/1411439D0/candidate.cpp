// rapidjson GenericReader::ParseValue for a bounded string cursor and a GenericDocument handler: dispatches on the
// next character; null, true and false are parsed here and pushed as values, the rest go to their own parsers.
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
// rapidjson's MemoryStream.
struct Cursor_1404C5F20
{
    const unsigned char* pCur;
    void* p8;
    const unsigned char* pEnd;

    __forceinline char Peek() const { return pCur == pEnd ? '\0' : (char)*pCur; }
    __forceinline char Take() { return pCur == pEnd ? '\0' : (char)*pCur++; }
    __forceinline unsigned long long Tell() const { return pCur - (const unsigned char*)p8; }
};
// rapidjson's EncodedInputStream over it.
struct Input_1411439D0
{
    Cursor_1404C5F20& tIs;

    __forceinline char Peek() const { return tIs.Peek(); }
    __forceinline char Take() { return tIs.Take(); }
    __forceinline unsigned long long Tell() const { return tIs.Tell(); }
};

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
struct Stack_140097AA0
{
    void ExpandLevels();   // 0x0000000140097AA0
};

// rapidjson's ParseResult.
struct Result_141144040
{
    int nCode;                      // 0x00
    unsigned long long nOffset;     // 0x08

    void Set(int nNewCode, unsigned long long nNewOffset) { nCode = nNewCode; nOffset = nNewOffset; }
};
struct Reader_141144040
{
    char _unk0x00[0x30];
    Result_141144040 tResult;       // 0x30

    void sub_0000000141143CE0(Cursor_1404C5F20** ppIs, Stack_1404CCE80* pHandler, bool bIsKey);   // 0x0000000141143CE0
    void sub_00000001411439D0(Cursor_1404C5F20** ppIs, Stack_1404CCE80* pHandler);
    void ParseNull(Input_1411439D0& tIs, Stack_1404CCE80* pHandler);
    void ParseTrue(Input_1411439D0& tIs, Stack_1404CCE80* pHandler);
    void ParseFalse(Input_1411439D0& tIs, Stack_1404CCE80* pHandler);
    void sub_0000000141144040(Cursor_1404C5F20** ppIs, Stack_1404CCE80* pHandler);   // 0x0000000141144040
    void sub_0000000141144300(Cursor_1404C5F20** ppIs, Stack_1404CCE80* pHandler);   // 0x0000000141144300
    void sub_00000001411444F0(Cursor_1404C5F20** ppIs, Stack_1404CCE80* pHandler);   // 0x00000001411444F0

    bool HasParseError() const { return tResult.nCode != 0; }
    void SetError(int nCode, unsigned long long nOffset) { tResult.Set(nCode, nOffset); }
};

static __forceinline Header_1404CCE80* Push_1411439D0(decltype(Stack_1404CCE80::tStack)* pStack)
{
    if (pStack->pEnd - pStack->pTop < (long long)sizeof(Header_1404CCE80))
        reinterpret_cast<Stack_140097AA0*>(pStack)->ExpandLevels();
    Header_1404CCE80* pValue = (Header_1404CCE80*)pStack->pTop;
    pStack->pTop += sizeof(Header_1404CCE80);
    return pValue;
}
static __forceinline bool Consume_1411439D0(Input_1411439D0& tIs, char cExpect)
{
    if (tIs.Peek() == cExpect)
    {
        tIs.Take();
        return true;
    }
    else
        return false;
}

__forceinline void Reader_141144040::ParseNull(Input_1411439D0& tIs, Stack_1404CCE80* pHandler)
{
    tIs.Take();
    if (Consume_1411439D0(tIs, 'u') && Consume_1411439D0(tIs, 'l') && Consume_1411439D0(tIs, 'l'))
    {
        Header_1404CCE80* pValue = Push_1411439D0(&pHandler->tStack);
        memset(pValue, 0, sizeof(Header_1404CCE80));
    }
    else
    {
        SetError(3, tIs.Tell());
    }
}
__forceinline void Reader_141144040::ParseTrue(Input_1411439D0& tIs, Stack_1404CCE80* pHandler)
{
    tIs.Take();
    if (Consume_1411439D0(tIs, 'r') && Consume_1411439D0(tIs, 'u') && Consume_1411439D0(tIs, 'e'))
    {
        Header_1404CCE80* pValue = Push_1411439D0(&pHandler->tStack);
        memset(pValue, 0, sizeof(Header_1404CCE80));
        pValue->nType = 0x0A;
    }
    else
    {
        SetError(3, tIs.Tell());
    }
}
__forceinline void Reader_141144040::ParseFalse(Input_1411439D0& tIs, Stack_1404CCE80* pHandler)
{
    tIs.Take();
    if (Consume_1411439D0(tIs, 'a') && Consume_1411439D0(tIs, 'l') && Consume_1411439D0(tIs, 's') && Consume_1411439D0(tIs, 'e'))
    {
        Header_1404CCE80* pValue = Push_1411439D0(&pHandler->tStack);
        memset(pValue, 0, sizeof(Header_1404CCE80));
        pValue->nType = 9;
    }
    else
    {
        SetError(3, tIs.Tell());
    }
}

// 0x00000001411439D0
void Reader_141144040::sub_00000001411439D0(Cursor_1404C5F20** ppIs, Stack_1404CCE80* pHandler)
{
    switch (((Input_1411439D0*)ppIs)->Peek())
    {
    case 'n': ParseNull(*(Input_1411439D0*)ppIs, pHandler); break;
    case 't': ParseTrue(*(Input_1411439D0*)ppIs, pHandler); break;
    case 'f': ParseFalse(*(Input_1411439D0*)ppIs, pHandler); break;
    case '"': sub_0000000141143CE0(ppIs, pHandler, false); break;
    case '{': sub_0000000141144040(ppIs, pHandler); break;
    case '[': sub_0000000141144300(ppIs, pHandler); break;
    default: sub_00000001411444F0(ppIs, pHandler); break;
    }
}
