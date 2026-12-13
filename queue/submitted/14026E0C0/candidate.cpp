extern "C" unsigned long long __cdecl strlen(const char* szString);
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

struct D2ItemDataStrc
{
    char _unk0x00[0x5F];
    char szPlayerName[0x3D];                // 0x5F
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char pad0x08[0x08];
    D2ItemDataStrc* pItemData;              // 0x10
};

// Sets the player name on an item (an ear), cut to 60 characters.
// 0x000000014026E0C0
void sub_000000014026E0C0(D2UnitStrc* pItem, const char* szName)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
    {
        char* szDest = pItem->pItemData->szPlayerName;
        const unsigned long long nFull = strlen(szName);
        const unsigned long long nLength = nFull < 0x3C ? nFull : 0x3C;
        memcpy(szDest, szName, nLength);
        szDest[nLength] = 0;
    }
}
