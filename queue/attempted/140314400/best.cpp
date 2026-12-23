// Iblis-Codex PLRSAVE_ReadLegacyItems (1.14d 0x00533350, Source/D2Game/PLAYER/PlrSave.cpp), made x64.
// D2R skips the key search for items whose seed reads -1 and asserts the save version.
#include "D2Assert.h"
#include <cstring>

struct D2GameStrc
{
    char unk00[0x106];
    unsigned char nVersion;                 // 0x106
};
struct D2UnitStrc;

#pragma pack(push, 1)
struct D2SavedItemStrc
{
    unsigned char nFlags;                   // 0x00
    unsigned char nSocketedItems;           // 0x01
    int nItemLevel;                         // 0x02
    int nSeed6;                             // 0x06
    char unk0A[0x16];
    int nItemIndex;                         // 0x20
    char unk24[0x4];
    int nSeed;                              // 0x28
    int nItemSeed;                          // 0x2C
    char unk30[0x41];
    int nItemCode;                          // 0x71
};
#pragma pack(pop)

struct D2ItemKeyStrc
{
    int nCode;
    int nIndex;
    int nLevel;
    int nSeed;
    int nItemSeed;
};

int sub_0000000140310D00(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2SavedItemStrc* pSavedItem, D2UnitStrc** ppItem, int* pCount);   // 0x0000000140310D00
int sub_0000000140311790(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2SavedItemStrc* pSavedItem, D2UnitStrc** ppItem, int* pCount, unsigned int dwVersion);   // 0x0000000140311790
int sub_0000000140313E00(unsigned char nVersion, D2SavedItemStrc* pSavedItem, unsigned char* pData);   // 0x0000000140313E00

// 0x0000000140314400
int PLRSAVE_ReadLegacyItems(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned char* pSection, unsigned int dwVersion, int nSize, int bCorpseItems, int* pSize)
{
    D2ItemKeyStrc keys[0x400];

    if (*(unsigned short*)pSection != 0x4D4A)
        return 14;

    unsigned char* pData = pSection + 2;
    const unsigned int nTotal16 = *(unsigned short*)pData;
    pData += 2;
    int nTotalSize = 4;
    nSize -= 4;
    long long nKeys = 0;
    for (unsigned int j = 0; j < nTotal16; ++j)
    {
        D2SavedItemStrc savedItem;
        memset(&savedItem, 0, sizeof(savedItem));
        D2_ASSERT(dwVersion <= 0x60);
        if (*(unsigned short*)pData != 0x4D4A)
            return 14;

        pData += 2;
        int nDataSize = sub_0000000140313E00(pGame->nVersion, &savedItem, pData);
        pData += nDataSize;
        nTotalSize += nDataSize + 2;
        nSize -= nDataSize + 2;

        if (savedItem.nSeed6 == -1)
        {
            for (int s = 0; s < savedItem.nSocketedItems; ++s)
            {
                memset(&savedItem, 0, sizeof(savedItem));
                if (*(unsigned short*)pData != 0x4D4A)
                    return 14;

                pData += 2;
                nDataSize = sub_0000000140313E00(pGame->nVersion, &savedItem, pData);
                pData += nDataSize;
                nTotalSize += nDataSize + 2;
                nSize -= nDataSize + 2;
            }
            continue;
        }

        for (long long k = 0; k < nKeys; ++k)
        {
            if (savedItem.nItemCode == keys[k].nCode && savedItem.nItemIndex == keys[k].nIndex && savedItem.nItemLevel == keys[k].nLevel
                && savedItem.nSeed == keys[k].nSeed && savedItem.nItemSeed == keys[k].nItemSeed)
            {
                for (int s = 0; s < savedItem.nSocketedItems; ++s)
                {
                    memset(&savedItem, 0, sizeof(savedItem));
                    if (*(unsigned short*)pData != 0x4D4A)
                        return 14;

                    pData += 2;
                    nDataSize = sub_0000000140313E00(pGame->nVersion, &savedItem, pData);
                    pData += nDataSize;
                    nTotalSize += nDataSize + 2;
                    nSize -= nDataSize + 2;
                }
                goto next_item;
            }

            keys[nKeys].nCode = savedItem.nItemCode;
            keys[nKeys].nIndex = savedItem.nItemIndex;
            keys[nKeys].nLevel = savedItem.nItemLevel;
            keys[nKeys].nSeed = savedItem.nSeed;
            keys[nKeys].nItemSeed = savedItem.nItemSeed;
            ++nKeys;
        }

        {
            int nCount = 0;
            D2UnitStrc* pItem = nullptr;
            if (bCorpseItems)
            {
                const int nResult = sub_0000000140311790(pGame, pPlayer, &savedItem, &pItem, &nCount, dwVersion);
                if (nResult)
                    return nResult;
            }
            else
            {
                if (sub_0000000140310D00(pGame, pPlayer, &savedItem, &pItem, &nCount))
                    continue;
            }

            for (int i = 0; i < nCount; ++i)
            {
                memset(&savedItem, 0, sizeof(savedItem));
                if (*(unsigned short*)pData != 0x4D4A)
                    return 14;

                pData += 2;
                nDataSize = sub_0000000140313E00(pGame->nVersion, &savedItem, pData);
                pData += nDataSize;
                nTotalSize += nDataSize + 2;
                nSize -= nDataSize + 2;

                if (savedItem.nSeed6 != -1)
                {
                    int nResult;
                    if (bCorpseItems)
                    {
                        int nUnused;
                        nResult = sub_0000000140311790(pGame, pPlayer, &savedItem, &pItem, &nUnused, dwVersion);
                    }
                    else
                    {
                        int nUnused;
                        nResult = sub_0000000140310D00(pGame, pPlayer, &savedItem, &pItem, &nUnused);
                    }

                    if (nResult)
                        return nResult;
                }
            }
        }
next_item:
        ;
    }

    *pSize = nTotalSize;
    return 0;
}
