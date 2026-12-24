struct Rect_14032CBD0
{
    int nX;                         // 0x00
    int nY;                         // 0x04
    int nW;                         // 0x08
    int nH;                         // 0x0C
};
struct Object_14032CBD0
{
    char pad0[0x80];
    Rect_14032CBD0 tRect;           // 0x80
};
struct Child_14032CBD0
{
    char pad0[0x78];
    void* pAttached;                // 0x78
};
struct Holder_14032CBD0
{
    char pad0[0x38];
    Child_14032CBD0* pChild;        // 0x38
};
struct Hit_14032CBD0
{
    int nType;                      // 0x00
    char pad4[0xC];
    Holder_14032CBD0* pHolder;      // 0x10
};
struct Request_14032CBD0
{
    int nId;                        // 0x00
    int nParam;                     // 0x04
    int nOffsetX;                   // 0x08
    char padC[0xC];
    void* pAttach;                  // 0x18
    int nMode;                      // 0x20
    int nOffsetY;                   // 0x24
};

struct Layout_14032CBD0
{
    Hit_14032CBD0* sub_000000014032CA00(Object_14032CBD0* pObject, int nMode, int nParam, int nX, int nY, int nId, int nUnused, short nFlags);   // 0x000000014032CA00
    void sub_0000000140320DB0(Hit_14032CBD0* pHit, void* pAttach);   // 0x0000000140320DB0
    void sub_000000014032CBD0(Object_14032CBD0* pObject, Request_14032CBD0* pRequest);
};

// 0x000000014032CBD0
void Layout_14032CBD0::sub_000000014032CBD0(Object_14032CBD0* pObject, Request_14032CBD0* pRequest)
{
    Rect_14032CBD0 tRect;
    if (pObject)
        tRect = pObject->tRect;
    else
        tRect = Rect_14032CBD0();
    int nUnused;
    Hit_14032CBD0* pHit = sub_000000014032CA00(pObject, pRequest->nMode, pRequest->nParam,
        tRect.nX + pRequest->nOffsetX, tRect.nY + pRequest->nOffsetY, pRequest->nId, nUnused,
        pRequest->nMode == 1 ? 0x10 : 0);
    if (!pHit)
        return;
    if (pRequest->nMode == 1) {
        Child_14032CBD0* pChild = (pHit->nType == 1 && pHit->pHolder) ? pHit->pHolder->pChild : nullptr;
        if (pRequest->pAttach) {
            pChild->pAttached = pRequest->pAttach;
            pRequest->pAttach = nullptr;
        }
    } else if (pRequest->nMode == 2) {
        sub_0000000140320DB0(pHit, pRequest->pAttach);
    }
}
