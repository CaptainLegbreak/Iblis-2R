// Ported from D2R 93847 0x00000001405D1B90 by tools/port93847.py (pair: same code, exact). The 93847 comments below are kept.
// 0x0000000140472EA0  Source/D2Game/Ai/AiPet.cpp
// D2R-only (pet AI). The heap step that sifts a hole down and pushes a value back up, over the pet AI's 0x28-byte
// actions ordered by weight (+0x10) from high to low. Action layout as in the verified 0x1405647E0; the loop shape
// as in the verified heap build 0x140563490, the push-up loop as MSVC's STL writes it. The comparator takes the actions by
// value and is passed by value (as in the verified median 0x1405D1AD0): its by-value copies are the 0x30 frame.

struct D2UnitStrc;

struct AiPetAction
{
    D2UnitStrc* pTarget;                               // +0x00
    void* p08;                                         // +0x08
    int nWeight;                                       // +0x10
    int nCost;                                         // +0x14
    int n18;                                           // +0x18
    int n1C;                                           // +0x1C
    int n20;                                           // +0x20
    unsigned char nTargetMode;                         // +0x24
    unsigned char bFixed;                              // +0x25
};

struct CompareActions
{
    bool operator()(AiPetAction tLeft, AiPetAction tRight) const
    {
        return tLeft.nWeight > tRight.nWeight;
    }
};

// 0x0000000140472EA0
void sub_0000000140472EA0(AiPetAction* pFirst, long long nHole, long long nBottom, AiPetAction* pValue, CompareActions tCompare)
{
    const long long nTop = nHole;
    long long nIndex = 2 * nHole + 2;
    for (; nIndex < nBottom; nIndex = 2 * nIndex + 2)
    {
        if (tCompare(pFirst[nIndex], pFirst[nIndex - 1]))
            --nIndex;
        pFirst[nHole] = pFirst[nIndex];
        nHole = nIndex;
    }

    if (nIndex == nBottom)
    {
        pFirst[nHole] = pFirst[nIndex - 1];
        nHole = nIndex - 1;
    }

    for (nIndex = (nHole - 1) >> 1; nHole > nTop && tCompare(pFirst[nIndex], *pValue); nIndex = (nHole - 1) >> 1)
    {
        pFirst[nHole] = pFirst[nIndex];
        nHole = nIndex;
    }
    pFirst[nHole] = *pValue;
}
