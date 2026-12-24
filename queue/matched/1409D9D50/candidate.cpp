struct Command_1409D9D50
{
    int nType;
    int nSize;
    void* pTarget;
    unsigned char aData[16];
};

struct Source_1409D9D50
{
    void* pUnknown00;
    void* pTarget;
    void* pUnknown10;
    unsigned char nFormat;
};

struct Value_1409D9D50
{
    unsigned char aBytes[16];
};

struct Arena_1409C7D30
{
    unsigned char aBuffer[8];

    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x00000001409C7D30
};
struct Object_1409D9D50
{
    unsigned char aUnknown00[0x20];
    Arena_1409C7D30 tArena;
};


extern const unsigned int g_0000000141590210[];   // 0x0000000141590210

struct OpInfo_000000014158F990
{
    unsigned int n00;
    unsigned int n04;
    unsigned int n08;
    unsigned int nOperands;        // 0x0C
};
extern const OpInfo_000000014158F990 g_000000014158F990[];   // 0x000000014158F990

static __forceinline OpInfo_000000014158F990 GetInfo(unsigned char nKind) { return g_000000014158F990[nKind]; }
// Returns the operands of a node kind in reverse order when the kind is flagged for it (copied into pReversed),
// or pOperands unchanged.
// 0x00000001409C3C80
static __declspec(noinline) void* sub_00000001409C3C80(unsigned char nKind, const void* pSource, void* pDest)
{
    const int* pOperands = static_cast<const int*>(pSource);
    int* pReversed = static_cast<int*>(pDest);
    if (nKind < 0x88 && (g_0000000141590210[nKind] & 0x100))
    {
        unsigned int i = GetInfo(nKind).nOperands, j = 0;
        while (i)
            pReversed[j++] = pOperands[--i];
        return pReversed;
    }
    return const_cast<int*>(pOperands);
}


// 0x00000001409D9D50
void sub_00000001409D9D50(Object_1409D9D50* pObject, Source_1409D9D50* pSource, const Value_1409D9D50* pValue)
{
    Command_1409D9D50* pCommand = static_cast<Command_1409D9D50*>(pObject->tArena.Allocate(0x20, 8));
    pCommand->nType = 10;
    pCommand->nSize = 0x20;
    pCommand->pTarget = pSource->pTarget;
    void* pDest = pCommand->aData;
    if (pDest != sub_00000001409C3C80(pSource->nFormat, pValue, pDest))
        *reinterpret_cast<Value_1409D9D50*>(pDest) = *pValue;
}
