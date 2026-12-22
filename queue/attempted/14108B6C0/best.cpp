extern int g_0000000141D38140;   // 0x0000000141D38140

struct Vec3_14108B6C0 { float x, y, z; };
struct Buffer_14108B6C0 { char* pData; unsigned int nCount; unsigned int nStride; };
struct Key_14108B6C0 { int nKey; int nType; int a08[3]; };
struct Keys_14108B6C0 { void* p00; Key_14108B6C0* pKeys; unsigned int nKeys; };
struct Source_14108B6C0 { char* pData; unsigned int n08; unsigned int nStride; };
struct Streams_14108B6C0
{
    char pad00[0x38];
    Keys_14108B6C0* pKeys;                  // 0x38
    char* pSources;                         // 0x40
    unsigned int n48;
    unsigned int nSourceStride;             // 0x4C
    unsigned int nFirst;                    // 0x50
    unsigned int nCount;                    // 0x54
};
struct Skin_14108B6C0 { char pad00[0x78]; Key_14108B6C0* pItems; unsigned int nItems; };
struct Model_14108B6C0 { char pad00[0x10]; void* p10; char pad18[0x20]; Skin_14108B6C0* pSkin; };
struct Owner_14108B6C0
{
    char pad00[0x98];
    Model_14108B6C0* pModel;                // 0x98
    char padA0[0x10];
    Streams_14108B6C0* pStreams;            // 0xB0
};

static __forceinline unsigned int Find(const Keys_14108B6C0* pKeys, int nKey)
{
    for (unsigned int i = 0; i < pKeys->nKeys; ++i)
        if (nKey == pKeys->pKeys[i].nKey)
            return i;
    return g_0000000141D38140;
}

// 0x000000014108B6C0
bool sub_000000014108B6C0(Buffer_14108B6C0* pOut, unsigned int nItem, Owner_14108B6C0* pOwner, int nType)
{
    Model_14108B6C0* pModel = pOwner->pModel;
    if (!pModel || !pModel->p10)
        return false;
    bool bDone = false;
    Streams_14108B6C0* pStreams = pOwner->pStreams;
    if (pStreams)
    {
        Skin_14108B6C0* pSkin = pModel->pSkin;
        if (nItem >= pSkin->nItems)
            return false;
        Keys_14108B6C0* pKeys = pStreams->pKeys;
        int nKey = pSkin->pItems[nItem].nKey;
        unsigned int i = Find(pKeys, nKey);
        if (i != g_0000000141D38140 && pKeys->pKeys[i].nType == nType)
        {
            Source_14108B6C0* pSource = (Source_14108B6C0*)(pStreams->pSources + i * pStreams->nSourceStride);
            unsigned int nStride = pSource->nStride;
            if (nStride == 0 || nStride >= 12)
            {
                const char* pFrom = pSource->pData + nStride * pStreams->nFirst;
                if (pFrom && pStreams->nCount)
                {
                    for (unsigned int k = 0; k < pOut->nCount; ++k)
                        *(Vec3_14108B6C0*)(pOut->pData + k * pOut->nStride) = *(const Vec3_14108B6C0*)(pFrom + k * nStride);
                    bDone = true;
                }
            }
        }
    }
    return bDone;
}
