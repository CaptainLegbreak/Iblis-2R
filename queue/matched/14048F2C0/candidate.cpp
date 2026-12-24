struct Settings_14048F2C0 { char pad00[0x60]; int n60; };
struct Owner_14048F2C0 { char pad00[0xDC4]; int nDC4; };
struct Entry_14048F2C0 { const char* szName; char pad08[0x50]; };
struct Child_14048F2C0
{
    char pad00[0xD8];
    Settings_14048F2C0* pSettings;          // 0xD8
    char padE0[0x68];
    int nIndex;                             // 0x148
};

struct Object_14048F2C0
{
    char pad000[0x168];
    Child_14048F2C0* pChild;                // 0x168
    char pad170[0x20];
    Owner_14048F2C0* pOwner;                // 0x190
    char pad198[0x90];
    Entry_14048F2C0* pEntries;              // 0x228
    unsigned long long nEntries;            // 0x230
};

// 0x000000014048F2C0
bool sub_000000014048F2C0(Object_14048F2C0* pThis)
{
    if (!pThis->pOwner || pThis->pOwner->nDC4 != 0)
        return false;
    Child_14048F2C0* pChild = pThis->pChild;
    if (!pChild || !pChild->pSettings->n60)
        return false;
    long long nIndex = pChild->nIndex;
    if ((int)nIndex < 0 || pThis->nEntries <= 0)
        return false;
    if (pThis->pEntries[nIndex].szName[0] == '_')
        return false;
    return true;
}
