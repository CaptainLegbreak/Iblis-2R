struct Item_140A1A2F0
{
    char _unk0x00[0x1A];
    unsigned char nType;            // 0x1A
    char _unk0x1B[0x5];
    unsigned long long nValue;      // 0x20
    char _unk0x28[0x10];
    unsigned int nIndex;            // 0x38
};

struct Source_140A1A2F0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Fn40(void* pOut, void* pKey, unsigned int* pValue, void* pExtra);   // 0x40
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual Item_140A1A2F0* Fn68(void* pKey);   // 0x68
};

struct Owner_140A1A2F0
{
    char _unk0x00[0x20];
    Source_140A1A2F0* pSource;      // 0x20
};

struct Compare_140A1A2F0
{
    Owner_140A1A2F0* pOwner;        // 0x00
    unsigned char* pMode;           // 0x08
};

extern const unsigned int g_0000000141670408[5];   // 0x0000000141670408
extern const unsigned int g_0000000141670420[5];   // 0x0000000141670420

// Sort predicate: orders two keys by the current mode's type rank, then by the source's value, the item value and the index.
// 0x0000000140A1A2F0
bool sub_0000000140A1A2F0(Compare_140A1A2F0* pThis, void* pLeft, void* pRight)
{
    unsigned char nMode = *pThis->pMode;
    Source_140A1A2F0* pSource = pThis->pOwner->pSource;
    Item_140A1A2F0* pA = pSource->Fn68(pLeft);
    Item_140A1A2F0* pB = pSource->Fn68(pRight);
    unsigned int nRankA = 0;
    unsigned int nRankB = 0;
    switch (nMode)
    {
    case 1:
        nRankA = g_0000000141670420[pA->nType];
        nRankB = g_0000000141670420[pB->nType];
        break;
    case 2:
        nRankA = g_0000000141670408[pA->nType];
        nRankB = g_0000000141670408[pB->nType];
        break;
    }
    if (nRankA < nRankB)
        return true;
    if (nRankA > nRankB)
        return false;
    void* pOutA;
    void* pOutB;
    unsigned int nA;
    unsigned int nB;
    pSource->Fn40(&pOutA, pLeft, &nA, 0);
    pSource->Fn40(&pOutB, pLeft, &nB, 0);
    if (nA > nB)
        return true;
    if (nA < nB)
        return false;
    if (pA->nValue > pB->nValue)
        return true;
    if (pA->nValue < pB->nValue)
        return false;
    return pA->nIndex < pB->nIndex;
}
