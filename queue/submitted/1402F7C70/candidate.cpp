struct D2DrlgCoordStrc
{
    int nPosX;
    int nPosY;
    int nWidth;
    int nHeight;
};

struct D2DrlgStrc;

struct D2DrlgLevelStrc
{
    char unk0x00[0x24];
    D2DrlgCoordStrc pLevelCoords;       // 0x24
    char unk0x34[0x184];
    D2DrlgLevelStrc* pNextLevel;        // 0x1B8
    char unk0x1C0[0x38];
    int nLevelId;                       // 0x1F8
};

struct D2DrlgStrc
{
    char unk0x00[0x868];
    D2DrlgLevelStrc* pLevel;            // 0x868
};

struct Node_140259460
{
    int id;
    int a[8];
    int b[8];
    int unused;
    Node_140259460* next;
};

struct Owner;

D2DrlgLevelStrc* sub_0000000140258560(unsigned char, D2DrlgStrc*, int); // 0x0000000140258560
// iblis: differs other units give it placeholder types (Item*, Owner*); it allocates the level that DRLG_GetLevel returns, as 0x1402EBAC0 and 0x140304F10 declare it
Node_140259460* sub_0000000140259460(unsigned char version, Owner* owner, int id); // 0x0000000140259460

inline D2DrlgLevelStrc* DRLG_GetLevel(unsigned char nVersion, D2DrlgStrc* pDrlg, int nLevelId)
{
    for (D2DrlgLevelStrc* pLevel = pDrlg->pLevel; pLevel; pLevel = pLevel->pNextLevel)
    {
        if (pLevel->nLevelId == nLevelId)
        {
            return pLevel;
        }
    }
    return sub_0000000140258560(nVersion, pDrlg, nLevelId);
}

inline int DRLG_CheckOverlappingWithOrthogonalMargin(D2DrlgCoordStrc* pDrlgCoord1, D2DrlgCoordStrc* pDrlgCoord2, int nOrthogonalDistanceMax)
{
    int nSignedDistanceX = 0;
    int nSignedDistanceY = 0;

    if (pDrlgCoord1->nPosX <= pDrlgCoord2->nPosX)
    {
        nSignedDistanceX = pDrlgCoord2->nPosX - pDrlgCoord1->nWidth - pDrlgCoord1->nPosX;
    }
    if (pDrlgCoord1->nPosX > pDrlgCoord2->nPosX)
    {
        nSignedDistanceX = pDrlgCoord1->nPosX - pDrlgCoord2->nWidth - pDrlgCoord2->nPosX;
    }

    if (pDrlgCoord1->nPosY <= pDrlgCoord2->nPosY)
    {
        nSignedDistanceY = pDrlgCoord2->nPosY - pDrlgCoord1->nHeight - pDrlgCoord1->nPosY;
    }
    if (pDrlgCoord1->nPosY > pDrlgCoord2->nPosY)
    {
        nSignedDistanceY = pDrlgCoord1->nPosY - pDrlgCoord2->nHeight - pDrlgCoord2->nPosY;
    }

    if (!nOrthogonalDistanceMax)
    {
        return nSignedDistanceX <= 0 && nSignedDistanceY <= 0;
    }

    if (nSignedDistanceX == 0 && nSignedDistanceY <= nOrthogonalDistanceMax)
    {
        return 1;
    }

    return nSignedDistanceY == 0 && nSignedDistanceX <= nOrthogonalDistanceMax;
}

inline Node_140259460* DRLG_SetWarpId(Node_140259460* pDrlgWarp, int nVis, int nWarp, int nId)
{
    for (int i = 0; i < 8; ++i)
    {
        if (pDrlgWarp->a[i] == nVis)
        {
            pDrlgWarp->b[i] = nWarp;
            return pDrlgWarp;
        }
    }

    if (nId == -1)
    {
        for (int i = 0; i < 8 && nId == -1; ++i)
        {
            if (!pDrlgWarp->a[i] && pDrlgWarp->b[i] == -1)
            {
                nId = i;
            }
        }
    }

    pDrlgWarp->a[nId] = nVis;
    pDrlgWarp->b[nId] = nWarp;
    return pDrlgWarp;
}

// 0x00000001402F7C70
void DRLGOUTPLACE_SetOverlapWarps(unsigned char nVersion, D2DrlgStrc* pDrlg, int nStartId, int nEndId)
{
    for (int i = nStartId; i <= nEndId; ++i)
    {
        D2DrlgLevelStrc* pLevel = DRLG_GetLevel(nVersion, pDrlg, i);
        Node_140259460* pDrlgWarp = sub_0000000140259460(nVersion, (Owner*)pDrlg, i);

        for (int j = nStartId; j <= nEndId; ++j)
        {
            if (i != j)
            {
                D2DrlgLevelStrc* pOtherLevel = DRLG_GetLevel(nVersion, pDrlg, j);
                if (DRLG_CheckOverlappingWithOrthogonalMargin(&pLevel->pLevelCoords, &pOtherLevel->pLevelCoords, -1))
                {
                    DRLG_SetWarpId(pDrlgWarp, j, -1, -1);
                }
            }
        }
    }
}
