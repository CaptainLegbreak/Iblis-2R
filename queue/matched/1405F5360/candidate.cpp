void* sub_00000001406DB100();   // 0x00000001406DB100

// A component pool: sparse pages of 256 slots (each a packed index, or 0xFFFFF in its low 20 bits when free),
// then the packed float values.
struct Pool_14058CF20
{
    char pad00[0x08];
    unsigned int** pPagesBegin;             // 0x08
    unsigned int** pPagesEnd;               // 0x10
    char pad18[0x38 - 0x18];
    float* pValues;                         // 0x38

    bool Contains(unsigned int nEntity) const
    {
        unsigned long long nPage = (nEntity >> 8) & 0xFFF;
        return nPage < (unsigned long long)(pPagesEnd - pPagesBegin) && pPagesBegin[nPage]
            && (pPagesBegin[nPage][nEntity & 0xFF] & 0xFFFFF) != 0xFFFFF;
    }

    unsigned int Index(unsigned int nEntity) const
    {
        return pPagesBegin[(nEntity >> 8) & 0xFFF][nEntity & 0xFF];
    }

    float* TryGet(unsigned int nEntity)
    {
        return Contains(nEntity) ? &pValues[Index(nEntity)] : nullptr;
    }
};

struct Registry_14058CF20
{
    Pool_14058CF20& Assure();   // 0x000000014058CF20
};

struct EntityList_1405F5360
{
    char pad00[0x10];
    unsigned int* pEntities;                // 0x10
    unsigned long long nCount;              // 0x18
};

struct Group_1405F5360
{
    EntityList_1405F5360* pList;            // 0x00
    char pad08[0x1E8 - 0x08];
};

extern Group_1405F5360 g_0000000141E1EA88[];   // 0x0000000141E1EA88

// Sets the float component of every entity in a group (up to 64) to the value.
// 0x00000001405F5360
void sub_00000001405F5360(unsigned int nGroup, float fValue)
{
    if (nGroup > 0x40)
        return;
    if (!g_0000000141E1EA88[(int)nGroup].pList)
        return;
    void* pRegistry = sub_00000001406DB100();
    EntityList_1405F5360* pList = g_0000000141E1EA88[(int)nGroup].pList;
    unsigned int* p = pList->pEntities;
    unsigned int* pEnd = p + pList->nCount;
    for (; p != pEnd; ++p)
    {
        unsigned int nEntity = *p;
        float* pTarget = (&((Registry_14058CF20*)pRegistry)->Assure())->TryGet(nEntity);
        if (pTarget)
            *pTarget = fValue;
    }
}
