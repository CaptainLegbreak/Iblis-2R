struct Point_1409905C0 { int x; int y; };
struct Slot_1409905C0 { unsigned char a[0x30]; };
struct Owner_1409905C0
{
    void* pContext;                   // 0x00
    int nResult;                      // 0x08
    unsigned char pad0C[0x18 - 0x0C];
    Slot_1409905C0 aSlots[2];         // 0x18
};

int sub_000000014098FDE0(Slot_1409905C0* pSlot, int x, int y, void* pContext, void* pExtra);   // 0x000000014098FDE0

__forceinline void Try_1409905C0(Owner_1409905C0* pOwner, unsigned int nIndex, const Point_1409905C0* pPoint)
{
    if (pOwner->nResult == 0)
    {
        int nResult = sub_000000014098FDE0(&pOwner->aSlots[nIndex > 1 ? 1 : nIndex], pPoint->x, pPoint->y, pOwner->pContext, 0);
        if (nResult)
            pOwner->nResult = nResult;
    }
}

// 0x00000001409905C0
void sub_00000001409905C0(Owner_1409905C0* pOwner, unsigned int nIndex, const Point_1409905C0* pFixed)
{
    int x = pFixed->x;
    int y = pFixed->y;
    Point_1409905C0 tPoint;
    tPoint.x = (x - (int)((unsigned)x >> 31) + 0x8000) >> 16;
    tPoint.y = (y - (int)((unsigned)y >> 31) + 0x8000) >> 16;
    Try_1409905C0(pOwner, nIndex, &tPoint);
}
