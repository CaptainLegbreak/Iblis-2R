struct Settings_1404DBAA0 { char pad00[0x60]; int n60; };
struct Owner_1404DBAA0 { char pad00[0xDC4]; int nDC4; };
struct Entry_1404DBAA0 { const char* szName; char pad08[0x50]; };
struct Child_1404DBAA0
{
    char pad00[0xD8];
    Settings_1404DBAA0* pSettings;          // 0xD8
    char padE0[0x68];
    int nIndex;                             // 0x148
};

struct Object_1404DBAA0
{
    char pad000[0x168];
    Child_1404DBAA0* pChild;                // 0x168
    char pad170[0x20];
    Owner_1404DBAA0* pOwner;                // 0x190
    char pad198[0x90];
    Entry_1404DBAA0* pEntries;              // 0x228
    unsigned long long nEntries;            // 0x230
};

// 0x00000001404DBAA0
bool sub_00000001404DBAA0(Object_1404DBAA0* pThis)
{
    if (!pThis->pOwner || pThis->pOwner->nDC4 != 0)
        return false;
    Child_1404DBAA0* pChild = pThis->pChild;
    if (!pChild || !pChild->pSettings->n60)
        return false;
    long long nIndex = pChild->nIndex;
    if ((int)nIndex < 0 || pThis->nEntries <= 0)
        return false;
    if (pThis->pEntries[nIndex].szName[0] == '_')
        return false;
    return true;
}
