struct Command_1409D9DC0
{
    int nType;
    int nSize;
    void* pTarget;
    unsigned char aData[16];
};

struct Source_1409D9DC0
{
    void* pUnknown00;
    void* pTarget;
    void* pUnknown10;
    unsigned char nFormat;
};

struct Value_1409D9DC0
{
    unsigned char aBytes[16];
};

struct Arena_1409C7D30
{
    unsigned char aBuffer[8];

    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x00000001409C7D30
};
struct Object_1409D9DC0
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
// 0x00000001409C3C10
static __declspec(noinline) const float* sub_00000001409C3C10(unsigned char nKind, const float* pOperands, float* pReversed)
{
    const float* const pResult = pOperands;
    if (nKind < 0x88 && (g_0000000141590210[nKind] & 0x100))
    {
        unsigned int i = GetInfo(nKind).nOperands, j = 0;
        while (i)
            pReversed[j++] = pOperands[--i];
        return pReversed;
    }
    return pResult;
}


// 0x00000001409D9DC0
void sub_00000001409D9DC0(Object_1409D9DC0* pObject, Source_1409D9DC0* pSource, const Value_1409D9DC0* pValue)
{
    Command_1409D9DC0* pCommand = static_cast<Command_1409D9DC0*>(pObject->tArena.Allocate(0x20, 8));
    pCommand->nType = 9;
    pCommand->nSize = 0x20;
    pCommand->pTarget = pSource->pTarget;
    void* pDest = pCommand->aData;
    if (pDest != sub_00000001409C3C10(pSource->nFormat, reinterpret_cast<const float*>(pValue), static_cast<float*>(pDest)))
        *reinterpret_cast<Value_1409D9DC0*>(pDest) = *pValue;
}
