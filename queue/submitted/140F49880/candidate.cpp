// The two face masks a callback may report (bit 0 front, bit 1 back).
struct FaceMasks_140F49880
{
    unsigned int nFirst;                    // 0x00
    unsigned int nSecond;                   // 0x04
};

typedef bool (*FaceCallback_140F49880)(void* pContext, void* pObject, FaceMasks_140F49880* pMasks);

struct Callbacks_140F49880
{
    char pad00[0xC0];
    void* pContext;                         // 0xC0
    FaceCallback_140F49880 pfnFaces;        // 0xC8
};

struct Object_140F49880
{
    char pad000[0x1C0];
    int nFace;                              // 0x1C0
};

struct Item_140F49880
{
    char pad00[0x38];
    Object_140F49880* pObject;              // 0x38
};

struct Filter_140F49880
{
    char pad00[0x10];
    Callbacks_140F49880* pCallbacks;        // 0x10
    int nFace;                              // 0x18
};

// Picks the face to use: the filter's face (or the object's when the filter has none) when the callback's first
// mask allows it, else the callback's second mask.
// 0x0000000140F49880
unsigned int sub_0000000140F49880(Filter_140F49880* pThis, Item_140F49880* pItem)
{
    unsigned int nSecond = 3;
    unsigned int nFirst = 3;
    Callbacks_140F49880* pCallbacksLocal = pThis->pCallbacks;
    Callbacks_140F49880*& pCallbacks = pCallbacksLocal;
    if (pCallbacks->pContext || pCallbacks->pfnFaces)
    {
        FaceMasks_140F49880 tMasks;
        tMasks.nFirst = nFirst;
        tMasks.nSecond = nFirst;
        FaceCallback_140F49880 pfnFaces = pCallbacks->pfnFaces;
        if (pfnFaces(pCallbacks->pContext, pItem->pObject, &tMasks))
        {
            nSecond = tMasks.nSecond & 3;
            nFirst = tMasks.nFirst & 3;
            if (!nFirst)
                nFirst = 3;
        }
    }
    unsigned int nBit;
    if (!pThis->nFace)
    {
        int nFace = pItem->pObject->nFace;
        if (nFace)
        {
            nBit = (nFace == 2) + 1;
            if (nFirst & nBit)
                return nBit;
        }
    }
    else
    {
        nBit = (pThis->nFace == 2) + 1;
        if (nFirst & nBit)
            return nBit;
    }
    return nSecond;
}
