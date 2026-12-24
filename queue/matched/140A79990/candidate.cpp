// Unless an error is already set, asks the service to open the item; on success clears its read-only bit, and reports out of memory when nothing came back.
struct Item_0000000140A79990
{
    char unk0x00[0x08];
    unsigned int nFlags;   // 0x08
};

struct Service_0000000140A79990;

struct ServiceTable_0000000140A79990
{
    char unk0x00[0x10];
    Item_0000000140A79990* (*pfnOpen)(void* pSource, Service_0000000140A79990* pService, void* pOptions, int* pStatus);   // 0x10
};

struct Service_0000000140A79990
{
    char unk0x00[0x38];
    ServiceTable_0000000140A79990* pTable;   // 0x38
};

struct Owner_0000000140A79990
{
    char unk0x00[0x148];
    Service_0000000140A79990* pService;   // 0x148
};

// 0x0000000140A79990
void* sub_0000000140A79990(Owner_0000000140A79990* pThis, void* pSource, int* pStatus)
{
    if (*pStatus > 0)
    {
        return pSource;
    }
    Service_0000000140A79990* pService = pThis->pService;
    Item_0000000140A79990* (*pfnOpen)(void*, Service_0000000140A79990*, void*, int*) = pService->pTable->pfnOpen;
    Item_0000000140A79990* pItem = pfnOpen(pSource, pService, 0, pStatus);
    if (*pStatus <= 0)
    {
        if (!pItem)
        {
            *pStatus = 7;
        }
        else
        {
            pItem->nFlags &= ~8u;
        }
    }
    return pItem;
}
