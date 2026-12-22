struct Command_140A4B6B0
{
    int nType;
    int nSize;
    void* pTarget;
    unsigned char aData[16];
};

struct Source_140A4B6B0
{
    void* pUnknown00;
    void* pTarget;
    void* pUnknown10;
    unsigned char nFormat;
};

struct Value_140A4B6B0
{
    unsigned char aBytes[16];
};

struct Arena_140A3AA20
{
    unsigned char aBuffer[8];

    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x0000000140A3AA20
};
struct Object_140A4B6B0
{
    unsigned char aUnknown00[0x40];
    Arena_140A3AA20 tArena;
};


extern const unsigned int g_0000000141671F90[];   // 0x0000000141671F90

struct OpInfo_0000000141671710
{
    unsigned int n00;
    unsigned int n04;
    unsigned int n08;
    unsigned int nOperands;        // 0x0C
};
extern const OpInfo_0000000141671710 g_0000000141671710[];   // 0x0000000141671710

static __forceinline OpInfo_0000000141671710 GetInfo(unsigned char nKind) { return g_0000000141671710[nKind]; }
// Returns the operands of a node kind in reverse order when the kind is flagged for it (copied into pReversed),
// or pOperands unchanged.
// 0x0000000140A36970
static __declspec(noinline) void* sub_0000000140A36970(unsigned char nKind, const void* pSource, void* pDest)
{
    const int* pOperands = static_cast<const int*>(pSource);
    int* pReversed = static_cast<int*>(pDest);
    if (nKind < 0x88 && (g_0000000141671F90[nKind] & 0x100))
    {
        unsigned int i = GetInfo(nKind).nOperands, j = 0;
        while (i)
            pReversed[j++] = pOperands[--i];
        return pReversed;
    }
    return const_cast<int*>(pOperands);
}


// 0x0000000140A4B6B0
void sub_0000000140A4B6B0(Object_140A4B6B0* pObject, Source_140A4B6B0* pSource, const Value_140A4B6B0* pValue)
{
    Command_140A4B6B0* pCommand = static_cast<Command_140A4B6B0*>(pObject->tArena.Allocate(0x20, 8));
    pCommand->nType = 10;
    pCommand->nSize = 0x20;
    pCommand->pTarget = pSource->pTarget;
    void* pDest = pCommand->aData;
    if (pDest != sub_0000000140A36970(pSource->nFormat, pValue, pDest))
        *reinterpret_cast<Value_140A4B6B0*>(pDest) = *pValue;
}
