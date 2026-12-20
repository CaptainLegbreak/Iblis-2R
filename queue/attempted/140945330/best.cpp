struct Ref_140945330
{
    void* pObject;
    int nId;

    Ref_140945330(void* pObjectIn, int nIdIn) : pObject(pObjectIn), nId(nIdIn) {}
    Ref_140945330(const Ref_140945330&) = default;
    Ref_140945330& operator=(const Ref_140945330&) = default;
};

struct Box_140945330
{
    float aValues[6];
};

struct Source_140945330
{
    char aUnk000[0x270];
    Ref_140945330 tFirst;               // 0x270
    Ref_140945330 tSecond;              // 0x280
    char aUnk290[0x310 - 0x290];
    int nKind;                          // 0x310
    int nFlags;                         // 0x314
    Box_140945330 tBox;                 // 0x318
    char aUnk330[0x33C - 0x330];
    int nA;                             // 0x33C
    int nB;                             // 0x340
};

#pragma pack(push, 4)
struct Entry_140945330
{
    int nId;                            // 0x00
    int nPad;                           // 0x04
    Source_140945330* pSource;          // 0x08
    int nKind;                          // 0x10
    int nFlags;                         // 0x14
    int nUnk18;                         // 0x18
    Box_140945330 tBox;                 // 0x1C
    int nA;                             // 0x34
    int nB;                             // 0x38
    char aUnk3C[0x48 - 0x3C];
    Ref_140945330 tFirst;               // 0x48
    Ref_140945330 tSecond;              // 0x58
};
#pragma pack(pop)

struct Vector_140945330
{
    Entry_140945330* pData;             // 0x00
    unsigned int nCount;                // 0x08
};

extern int g_0000000141D38140;   // 0x0000000141D38140
int* sub_000000014093F9D0(Vector_140945330* pVector, int* pId);   // 0x000000014093F9D0

// Adds an entry for this source to the vector and fills it from the source; returns false when no id was given.
// 0x0000000140945330
bool sub_0000000140945330(Source_140945330* pThis, Vector_140945330* pVector)
{
    int nId;
    if (*sub_000000014093F9D0(pVector, &nId) == g_0000000141D38140)
        return false;
    Entry_140945330* pEntry = &pVector->pData[pVector->nCount - 1];
    pEntry->pSource = pThis;
    pEntry->nKind = pThis->nKind;
    pEntry->tBox = pThis->tBox;
    pEntry->tFirst = Ref_140945330(pThis->tFirst.pObject, pThis->tFirst.nId);
    pEntry->tSecond = Ref_140945330(pThis->tSecond.pObject, pThis->tSecond.nId);
    pEntry->nFlags = pThis->nFlags;
    pEntry->nA = pThis->nA;
    pEntry->nB = pThis->nB;
    return true;
}
