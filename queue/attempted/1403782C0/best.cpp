struct Rect_1403782C0
{
    int nX;                         // 0x00
    int nY;                         // 0x04
    int nW;                         // 0x08
    int nH;                         // 0x0C
};
struct Object_1403782C0
{
    char pad0[0x80];
    Rect_1403782C0 tRect;           // 0x80
};
struct Child_1403782C0
{
    char pad0[0x78];
    void* pAttached;                // 0x78
};
struct Holder_1403782C0
{
    char pad0[0x38];
    Child_1403782C0* pChild;        // 0x38
};
struct Hit_1403782C0
{
    int nType;                      // 0x00
    char pad4[0xC];
    Holder_1403782C0* pHolder;      // 0x10
};
struct Request_1403782C0
{
    int nId;                        // 0x00
    int nParam;                     // 0x04
    int nOffsetX;                   // 0x08
    char padC[0xC];
    void* pAttach;                  // 0x18
    int nMode;                      // 0x20
    int nOffsetY;                   // 0x24
};

struct Layout_1403782C0
{
    Hit_1403782C0* sub_00000001403780F0(Object_1403782C0* pObject, int nMode, int nParam, int nX, int nY, int nId, int nUnused, short nFlags);   // 0x00000001403780F0
    void sub_000000014036C1A0(Hit_1403782C0* pHit, void* pAttach);   // 0x000000014036C1A0
    void sub_00000001403782C0(Object_1403782C0* pObject, Request_1403782C0* pRequest);
};

// 0x00000001403782C0
void Layout_1403782C0::sub_00000001403782C0(Object_1403782C0* pObject, Request_1403782C0* pRequest)
{
    Rect_1403782C0 tRect;
    if (pObject)
        tRect = pObject->tRect;
    else
        tRect = Rect_1403782C0();
    int nUnused;
    Hit_1403782C0* pHit = sub_00000001403780F0(pObject, pRequest->nMode, pRequest->nParam,
        tRect.nX + pRequest->nOffsetX, tRect.nY + pRequest->nOffsetY, pRequest->nId, nUnused,
        pRequest->nMode == 1 ? 0x10 : 0);
    if (!pHit)
        return;
    if (pRequest->nMode == 1) {
        Child_1403782C0* pChild = (pHit->nType == 1 && pHit->pHolder) ? pHit->pHolder->pChild : nullptr;
        if (pRequest->pAttach) {
            pChild->pAttached = pRequest->pAttach;
            pRequest->pAttach = nullptr;
        }
    } else if (pRequest->nMode == 2) {
        sub_000000014036C1A0(pHit, pRequest->pAttach);
    }
}
