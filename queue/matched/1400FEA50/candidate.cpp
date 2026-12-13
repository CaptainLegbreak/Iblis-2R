// Sets or clears flag bits on an item's data, as a packed 13-byte request asks.

struct Unit;
Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30

#pragma pack(push, 1)
struct Request_1400FEA50
{
    unsigned char nType;                    // 0x00
    int nUnitId;                            // 0x01
    unsigned int dwFlags;                   // 0x05
    int bSet;                               // 0x09
};
#pragma pack(pop)

struct ItemData_1400FEA50
{
    char aUnk00[0x18];
    unsigned int dwFlags;                   // 0x18
};

struct Unit_1400FEA50
{
    int nUnitType;                          // 0x00
    char aUnk04[0x10 - 0x04];
    ItemData_1400FEA50* pItemData;          // 0x10
};

// 0x00000001400FEA50
void sub_00000001400FEA50(const Request_1400FEA50* pRequest)
{
    Request_1400FEA50 tRequest = *pRequest;
    Unit_1400FEA50* pUnit = (Unit_1400FEA50*)sub_000000014006DD30(tRequest.nUnitId, 4);
    if (!pUnit || pUnit->nUnitType != 4)
        return;
    ItemData_1400FEA50* pItemData = pUnit->pItemData;
    if (!pItemData)
        return;
    unsigned int dwCurrent = pItemData->dwFlags;
    unsigned int dwFlags = tRequest.dwFlags;
    if (tRequest.bSet)
        pItemData->dwFlags = dwFlags | dwCurrent;
    else
        pItemData->dwFlags = ~dwFlags & dwCurrent;
}
