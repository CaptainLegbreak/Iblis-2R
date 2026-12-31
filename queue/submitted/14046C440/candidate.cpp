// iblis: std:c++17
struct D2UnitStrc;
struct D2GameStrc;
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct AiPetEntry
{
    unsigned char data[0x10];
};

struct AiPetEntryVector
{
    AiPetEntry* pData;                                 // +0x00
    unsigned long long nSize;                          // +0x08
    unsigned long long nCapacity : 63;                 // +0x10
    unsigned long long bInline : 1;                    // the top bit: inline storage
    AiPetEntry aInline[25];                            // +0x18

    // the stores in this order: with the size and the capacity written next to each other, MSVC merges them
    __forceinline AiPetEntryVector()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 25;
        bInline = 1;
    }

    __forceinline ~AiPetEntryVector()
    {
        if (!bInline)
        {
            void* const pAllocation = pData;
            sub_0000000140B3AC60()->Free(pAllocation);
        }
    }
};

struct AiPetParams
{
    int nValue00 = 784;                                // +0x00
    int nValue04 = 2500;                               // +0x04
    int nValue08 = 60;                                 // +0x08
    int nValue0C = 0;                                  // +0x0C
    int nValue10 = 0;                                  // +0x10
    short nValue14 = 0;                                // +0x14
    int nValue18 = 0;                                  // +0x18
    bool bValue1C = false;                             // +0x1C
    int nValue20 = 0;                                  // +0x20
    int nValue24 = 16;                                 // +0x24
    unsigned char bValue28 = 0;                         // +0x28
    int nValue2C = 0;                                  // +0x2C
    int nValue30 = 0;                                  // +0x30
    int nValue34 = 225;                                // +0x34
    int nValue38 = 0;                                  // +0x38
    int nValue3C = 25;                                 // +0x3C
    int nValue40 = 625;                                // +0x40
    int nValue44 = 0;                                  // +0x44
    int nValue48 = 0;                                  // +0x48
    int nValue4C = 0;                                  // +0x4C
    long long nValue50 = 0;                            // +0x50
    int nValue58 = -1;                                 // +0x58
    int nValue5C = 0;                                  // +0x5C
    int nValue60 = 0;                                  // +0x60
    int nValue64 = 0;                                  // +0x64
    int nValue68 = 0;                                  // +0x68
    int nValue6C = 0;                                  // +0x6C
    int nPetCount = 0;                                 // +0x70
    AiPetEntryVector tPets;                            // +0x78

    AiPetParams()
    {
    }

    AiPetParams& operator=(AiPetParams&& tOther);   // 0x000000014046C780
};

struct AiPetGatherContext
{
    D2UnitStrc* pSelf;                                 // +0x00
    AiPetParams* pParams;                              // +0x08
};

struct D2MonsterDataStrc
{
    char unk0x00[0x40];
    void* pLastTarget;                      // 0x40
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0xC];
    D2MonsterDataStrc* pMonsterData;        // 0x010
};
struct D2MonStatsTxt
{
    char unk0x00[0x90];
    short nAiParams[8][3];                  // 0x90
};
struct D2AiControlStrc
{
    char unk0x00[0x44];
    int dwAiParam[3];                       // 0x44
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x20];
    D2MonStatsTxt* pMonstatsTxt;            // 0x28
};
void GatherPet(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, void*);   // 0x000000014046C160
// iblis: differs the same object, seen through the types this unit names
void sub_0000000140319DF0(D2GameStrc*, D2UnitStrc*, void (*)(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, void*), void*, bool);   // 0x0000000140319DF0
// iblis: differs the fifth flag, which the link removed at most calls; its place in the frame is still there
D2UnitStrc* sub_000000014046BF50(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014046BF50
int UNITS_GetCurrentLifePercentage(D2UnitStrc* pUnit);   // 0x000000014023A4B0

inline D2MonsterDataStrc* MONSTERS_GetData(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return nullptr;
    return pUnit->pMonsterData;
}
inline void MONSTERS_ClearLastTarget(D2UnitStrc* pUnit)
{
    D2MonsterDataStrc* pData = MONSTERS_GetData(pUnit);
    if (pData)
        pData->pLastTarget = nullptr;
}
inline int Square(int n) { return n * n; }
template <class T> inline const T& Clamp(const T& nValue, const T& nLow, const T& nHigh) { return nValue < nLow ? nLow : nHigh < nValue ? nHigh : nValue; }
template <class T> inline const T& Clamp2(const T& nValue, const T& nLow, const T& nHigh) { return nValue < nLow ? nLow : nValue > nHigh ? nHigh : nValue; }
template <class T> inline T Clamp3(const T& nValue, const T& nLow, const T& nHigh) { return nValue < nLow ? nLow : nHigh < nValue ? nHigh : nValue; }
template <class T> inline T Clamp4(const T nValue, const T& nLow, const T& nHigh) { return nValue < nLow ? nLow : nHigh < nValue ? nHigh : nValue; }
// Sets a pet's parameters from its monster's record and its own state, and gathers the owner's other pets into them.
// 0x000000014046C440
void sub_000000014046C440(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pOwner, D2AiTickParamStrc* pAiTickParam, AiPetParams* pParams)
{
    *pParams = AiPetParams();
    if (pAiTickParam->pMonstatsTxt)
    {
        pParams->nValue00 = Square(pAiTickParam->pMonstatsTxt->nAiParams[0][0]);
        pParams->nValue04 = Square(pAiTickParam->pMonstatsTxt->nAiParams[0][1]);
        pParams->nValue08 = pAiTickParam->pMonstatsTxt->nAiParams[0][2];
        pParams->nValue0C = pAiTickParam->pMonstatsTxt->nAiParams[1][0];
        pParams->nValue10 = pAiTickParam->pMonstatsTxt->nAiParams[1][1];
        pParams->nValue14 = pAiTickParam->pMonstatsTxt->nAiParams[1][2];
        pParams->nValue18 = Clamp<int>(pAiTickParam->pMonstatsTxt->nAiParams[2][0], 0, 2);
        pParams->bValue1C = pAiTickParam->pMonstatsTxt->nAiParams[2][1] != 0;
        pParams->nValue20 = Clamp<int>(pAiTickParam->pMonstatsTxt->nAiParams[2][2], 0, 1);
        pParams->nValue24 = pAiTickParam->pMonstatsTxt->nAiParams[3][0];
        {
            unsigned char nByte;
            const short nShort = pAiTickParam->pMonstatsTxt->nAiParams[3][1];
            if (nShort < 0)
                nByte = 0;
            else
                nByte = static_cast<unsigned char>(nShort > 13 ? 13 : nShort);
            pParams->bValue28 = nByte;
        } 
        pParams->nValue2C = pAiTickParam->pMonstatsTxt->nAiParams[3][2];
        pParams->nValue30 = Square(pAiTickParam->pMonstatsTxt->nAiParams[4][0]);
        pParams->nValue34 = Square(pAiTickParam->pMonstatsTxt->nAiParams[4][1]);
        pParams->nValue38 = pAiTickParam->pMonstatsTxt->nAiParams[4][2];
        pParams->nValue3C = Square(pAiTickParam->pMonstatsTxt->nAiParams[5][0]);
        pParams->nValue40 = Square(pAiTickParam->pMonstatsTxt->nAiParams[5][1]);
        pParams->nValue44 = pAiTickParam->pMonstatsTxt->nAiParams[5][2];
        pParams->nValue48 = pAiTickParam->pMonstatsTxt->nAiParams[6][0];
        pParams->nValue4C = pAiTickParam->pMonstatsTxt->nAiParams[6][1];
    }
    pParams->nValue50 = reinterpret_cast<long long>(sub_000000014046BF50(pGame, pUnit));
    pParams->nValue58 = pAiTickParam->pAiControl->dwAiParam[0];
    pParams->nValue5C = pAiTickParam->pAiControl->dwAiParam[1];
    pParams->nValue60 = pAiTickParam->pAiControl->dwAiParam[2];
    MONSTERS_ClearLastTarget(pUnit);
    pParams->nValue64 = UNITS_GetCurrentLifePercentage(pUnit);
    if (pOwner)
    {
        pParams->nValue68 = UNITS_GetCurrentLifePercentage(pOwner);
        if (pOwner->dwUnitType == 0)
        {
            AiPetGatherContext tContext = { pUnit, pParams };
            sub_0000000140319DF0(pGame, pOwner, GatherPet, &tContext, false);
        }
    }
}
