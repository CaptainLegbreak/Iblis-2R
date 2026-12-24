// rapidjson GenericReader::ParseValue for a bounded string cursor and a GenericDocument handler: dispatches on the
// next character; null, true and false are parsed here and pushed as values, the rest go to their own parsers.
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
// rapidjson's MemoryStream.
struct Cursor_140479FA0
{
    const unsigned char* pCur;
    void* p8;
    const unsigned char* pEnd;

    __forceinline char Peek() const { return pCur == pEnd ? '\0' : (char)*pCur; }
    __forceinline char Take() { return pCur == pEnd ? '\0' : (char)*pCur++; }
    __forceinline unsigned long long Tell() const { return pCur - (const unsigned char*)p8; }
};
// rapidjson's EncodedInputStream over it.
struct Input_1410BF390
{
    Cursor_140479FA0& tIs;

    __forceinline char Peek() const { return tIs.Peek(); }
    __forceinline char Take() { return tIs.Take(); }
    __forceinline unsigned long long Tell() const { return tIs.Tell(); }
};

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
struct Stack_140087450
{
    void ExpandLevels();   // 0x0000000140087450
};

// rapidjson's ParseResult.
struct Result_1410BFA00
{
    int nCode;                      // 0x00
    unsigned long long nOffset;     // 0x08

    void Set(int nNewCode, unsigned long long nNewOffset) { nCode = nNewCode; nOffset = nNewOffset; }
};
struct Reader_1410BFA00
{
    char _unk0x00[0x30];
    Result_1410BFA00 tResult;       // 0x30

    void sub_00000001410BF6A0(Cursor_140479FA0** ppIs, Stack_140480A50* pHandler, bool bIsKey);   // 0x00000001410BF6A0
    void sub_00000001410BF390(Cursor_140479FA0** ppIs, Stack_140480A50* pHandler);
    void ParseNull(Input_1410BF390& tIs, Stack_140480A50* pHandler);
    void ParseTrue(Input_1410BF390& tIs, Stack_140480A50* pHandler);
    void ParseFalse(Input_1410BF390& tIs, Stack_140480A50* pHandler);
    void sub_00000001410BFA00(Cursor_140479FA0** ppIs, Stack_140480A50* pHandler);   // 0x00000001410BFA00
    void sub_00000001410BFCC0(Cursor_140479FA0** ppIs, Stack_140480A50* pHandler);   // 0x00000001410BFCC0
    void sub_00000001410BFEB0(Cursor_140479FA0** ppIs, Stack_140480A50* pHandler);   // 0x00000001410BFEB0

    bool HasParseError() const { return tResult.nCode != 0; }
    void SetError(int nCode, unsigned long long nOffset) { tResult.Set(nCode, nOffset); }
};

static __forceinline Header_140480A50* Push_1410BF390(decltype(Stack_140480A50::tStack)* pStack)
{
    if (pStack->pEnd - pStack->pTop < (long long)sizeof(Header_140480A50))
        reinterpret_cast<Stack_140087450*>(pStack)->ExpandLevels();
    Header_140480A50* pValue = (Header_140480A50*)pStack->pTop;
    pStack->pTop += sizeof(Header_140480A50);
    return pValue;
}
static __forceinline bool Consume_1410BF390(Input_1410BF390& tIs, char cExpect)
{
    if (tIs.Peek() == cExpect)
    {
        tIs.Take();
        return true;
    }
    else
        return false;
}

__forceinline void Reader_1410BFA00::ParseNull(Input_1410BF390& tIs, Stack_140480A50* pHandler)
{
    tIs.Take();
    if (Consume_1410BF390(tIs, 'u') && Consume_1410BF390(tIs, 'l') && Consume_1410BF390(tIs, 'l'))
    {
        Header_140480A50* pValue = Push_1410BF390(&pHandler->tStack);
        memset(pValue, 0, sizeof(Header_140480A50));
    }
    else
    {
        SetError(3, tIs.Tell());
    }
}
__forceinline void Reader_1410BFA00::ParseTrue(Input_1410BF390& tIs, Stack_140480A50* pHandler)
{
    tIs.Take();
    if (Consume_1410BF390(tIs, 'r') && Consume_1410BF390(tIs, 'u') && Consume_1410BF390(tIs, 'e'))
    {
        Header_140480A50* pValue = Push_1410BF390(&pHandler->tStack);
        memset(pValue, 0, sizeof(Header_140480A50));
        pValue->nType = 0x0A;
    }
    else
    {
        SetError(3, tIs.Tell());
    }
}
__forceinline void Reader_1410BFA00::ParseFalse(Input_1410BF390& tIs, Stack_140480A50* pHandler)
{
    tIs.Take();
    if (Consume_1410BF390(tIs, 'a') && Consume_1410BF390(tIs, 'l') && Consume_1410BF390(tIs, 's') && Consume_1410BF390(tIs, 'e'))
    {
        Header_140480A50* pValue = Push_1410BF390(&pHandler->tStack);
        memset(pValue, 0, sizeof(Header_140480A50));
        pValue->nType = 9;
    }
    else
    {
        SetError(3, tIs.Tell());
    }
}

// 0x00000001410BF390
void Reader_1410BFA00::sub_00000001410BF390(Cursor_140479FA0** ppIs, Stack_140480A50* pHandler)
{
    switch (((Input_1410BF390*)ppIs)->Peek())
    {
    case 'n': ParseNull(*(Input_1410BF390*)ppIs, pHandler); break;
    case 't': ParseTrue(*(Input_1410BF390*)ppIs, pHandler); break;
    case 'f': ParseFalse(*(Input_1410BF390*)ppIs, pHandler); break;
    case '"': sub_00000001410BF6A0(ppIs, pHandler, false); break;
    case '{': sub_00000001410BFA00(ppIs, pHandler); break;
    case '[': sub_00000001410BFCC0(ppIs, pHandler); break;
    default: sub_00000001410BFEB0(ppIs, pHandler); break;
    }
}
