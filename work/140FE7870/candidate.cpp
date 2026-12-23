extern "C" int abs(int n);
#pragma intrinsic(abs)

struct sub_0000000141003B10_Row
{
    int nValue, nUnused04, nUnused08;
};
extern sub_0000000141003B10_Row g_0000000141D26A50[];   // 0x0000000141D26A50

namespace
{
// Returns the signed component selected by one of six axis directions, or 1 for an unknown direction. The verified
// body sits in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x0000000140F088A0
__declspec(noinline) int sub_0000000140F088A0(int axis, int index)
{
    sub_0000000141003B10_Row v = g_0000000141D26A50[index];
    int result = 1;
    switch (axis)
    {
    case 0: return -v.nValue;
    case 1: return v.nValue;
    case 2: return -v.nUnused04;
    case 3: return v.nUnused04;
    case 4: return v.nUnused08;
    case 5: result = -v.nUnused08; break;
    default: break;
    }
    return result;
}
}

struct sub_0000000140F08780_Axis
{
    float aValues[3];
};

// Builds a unit axis vector: the component picked by the direction is +1 or -1, the others 0.
// 0x0000000140F08780
static __declspec(noinline) sub_0000000140F08780_Axis* sub_0000000140F08780(sub_0000000140F08780_Axis* pOut, int nFirst, int nSecond)
{
    int nAxis = sub_0000000140F088A0(nFirst, nSecond);
    pOut->aValues[0] = 0.0f;
    pOut->aValues[1] = 0.0f;
    pOut->aValues[2] = 0.0f;
    pOut->aValues[static_cast<unsigned int>(abs(nAxis) - 1)] = static_cast<float>(nAxis < 0 ? -1 : 1);
    return pOut;
}

struct Desc
{
    void* pItems;
    unsigned int nCount;
    unsigned int nType;
};

struct Vec4
{
    float x, y, z, w;
};

struct Range
{
    void* pData;
    int nCount;
    int nStride;
};

struct Obj
{
    virtual void v0();
    virtual Obj* Lookup();
    virtual void v2();
    virtual void v3();
    virtual void Update(const Range& r1, const Range& r2, const Range& r3, const Range& r4, int nMode);
    unsigned char pad_008[0x20];
    int nKey;             // +0x28
    unsigned char pad_02c[0xc];
    unsigned char bFlag;  // +0x38
};

struct KeyStore
{
    unsigned char pad_000[8];
    void* pMap;           // +8
    unsigned char pad_010[8];
    int* pKeys;           // +0x18
};

struct Wrapper
{
    unsigned char pad_000[8];
    KeyStore* pStore;     // +8
};

Obj* sub_0000000140FEC100(Obj* pB, void* pMap, int nKey1, int nKey2);   // 0x0000000140FEC100
void sub_0000000140805AE0(void* pDst, const void* pSrc, int nCount);   // 0x0000000140805AE0
extern int g_0000000141D38140;   // 0x0000000141D38140
extern int g_0000000141F64F2C;   // 0x0000000141F64F2C

// 0x0000000140FE7870
void sub_0000000140FE7870(Desc* pA, Obj* pB, Desc* pC, Wrapper* pD)
{
    if (pA->nType != 12 && pA->nCount != 1)
        return;

    KeyStore* pStore = pD != 0 ? pD->pStore : 0;

    Vec4 vec;
    sub_0000000140F08780_Axis dir;
    (void)sub_0000000140F08780(&dir, 0, g_0000000141F64F2C);
    vec.x = dir.aValues[0];
    vec.y = dir.aValues[1];
    vec.z = dir.aValues[2];
    vec.w = 0.0f;
    volatile float* pd = dir.aValues;
    pd[0] = vec.x;
    pd[1] = vec.y;
    pd[2] = vec.z;

    int nMode = pB->bFlag != 0 ? 2 : 0;
    int nKey = pB->nKey;
    int nZero = 0;
    Range r1, r2, r3, r4;

    if (nKey != g_0000000141D38140 && (pD != 0 || pStore != 0))
    {
        unsigned int nCount = pA->nCount;
        unsigned int nStart = 0;
        void* pMap = pStore->pMap;
        int* pKeys = pStore->pKeys;
        int nFirstKey = pKeys[0];
        Obj* pCurrent = sub_0000000140FEC100(pB, pMap, nFirstKey, nKey);

        for (unsigned int i = 1; i < nCount; i++)
        {
            int nCurKey = pKeys[i];
            if (nCurKey == nFirstKey)
                continue;
            Obj* pFound = sub_0000000140FEC100(pB, pMap, nCurKey, nKey);
            if (pFound == pCurrent)
                continue;
            int nRange = (int)(i - nStart);
            if (pCurrent != 0)
            {
                r1 = Range{ (char*)pA->pItems + nStart * pA->nType, nRange, (int)pA->nType };
                r2 = Range{ &vec, nRange, 0 };
                r3 = Range{ (char*)pC->pItems + nStart * pC->nType, nRange, (int)pC->nType };
                r4 = Range{ &nZero, nRange, 0 };
                pCurrent->Update(r1, r2, r3, r4, nMode);
            }
            else
            {
                sub_0000000140805AE0((char*)pA->pItems + nStart * pA->nType, &dir, nRange);
            }
            pCurrent = pFound;
            nStart = i;
            nFirstKey = nCurKey;
        }

        if (nStart != nCount)
        {
            int nRange = (int)(nCount - nStart);
            if (pCurrent != 0)
            {
                r1 = Range{ (char*)pA->pItems + nStart * pA->nType, nRange, (int)pA->nType };
                r2 = Range{ &vec, nRange, 0 };
                r3 = Range{ (char*)pC->pItems + nStart * pC->nType, nRange, (int)pC->nType };
                r4 = Range{ &nZero, nRange, 0 };
                pCurrent->Update(r1, r2, r3, r4, nMode);
            }
            else
            {
                sub_0000000140805AE0((char*)pA->pItems + nStart * pA->nType, &dir, nRange);
            }
        }
        return;
    }

    Obj* pObj = pB->Lookup();
    if (pObj == 0)
    {
        sub_0000000140805AE0(pA->pItems, &dir, pA->nCount);
    }
    else
    {
        r1 = Range{ pA->pItems, (int)pA->nCount, (int)pA->nType };
        r2 = Range{ &vec, (int)pA->nCount, 0 };
        r3 = Range{ pC->pItems, (int)pA->nCount, (int)pC->nType };
        r4 = Range{ &nZero, (int)pA->nCount, 0 };
        pObj->Update(r1, r2, r3, r4, nMode);
    }
}
