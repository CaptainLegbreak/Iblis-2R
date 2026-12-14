struct Point_140A031D0 { int x; int y; };
struct Slot_140A031D0 { unsigned char a[0x30]; };
struct Owner_140A031D0
{
    void* pContext;                   // 0x00
    int nResult;                      // 0x08
    unsigned char pad0C[0x18 - 0x0C];
    Slot_140A031D0 aSlots[2];         // 0x18
};

int sub_0000000140A029F0(Slot_140A031D0* pSlot, int x, int y, void* pContext, void* pExtra);   // 0x0000000140A029F0

__forceinline void Try_140A031D0(Owner_140A031D0* pOwner, unsigned int nIndex, const Point_140A031D0* pPoint)
{
    if (pOwner->nResult == 0)
    {
        int nResult = sub_0000000140A029F0(&pOwner->aSlots[nIndex > 1 ? 1 : nIndex], pPoint->x, pPoint->y, pOwner->pContext, 0);
        if (nResult)
            pOwner->nResult = nResult;
    }
}

// 0x0000000140A031D0
void sub_0000000140A031D0(Owner_140A031D0* pOwner, unsigned int nIndex, const Point_140A031D0* pFixed)
{
    int x = pFixed->x;
    int y = pFixed->y;
    Point_140A031D0 tPoint;
    tPoint.x = (x - (int)((unsigned)x >> 31) + 0x8000) >> 16;
    tPoint.y = (y - (int)((unsigned)y >> 31) + 0x8000) >> 16;
    Try_140A031D0(pOwner, nIndex, &tPoint);
}
