// From Iblis-Codex PLRSAVE_ReadLegacyItemData (1.14d 0x00532F30, Source/D2Game/PLAYER/PlrSave.cpp), made x64 for D2R:
// the data version comes first, and ear names hold 61 8-bit characters once the item format is past 0x61.
#include "D2Assert.h"

extern "C" void* __cdecl memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

struct D2BitBufferStrc
{
    unsigned char* pBuffer;                 // 0x00
    long long nBits;                        // 0x08
    long long nPos;                         // 0x10
    long long nPosBits;                     // 0x18
    int bFull;                              // 0x20
};

#pragma pack(push, 1)
struct D2SavedItemStrc
{
    unsigned char nBodyLoc;                 // 0x00
    unsigned char nSocketedItems;           // 0x01
    int nItemLevel;                         // 0x02
    int nItemId;                            // 0x06
    unsigned char nSpawnType;               // 0x0A
    unsigned char nItemQuality;             // 0x0B
    int nQuantity;                          // 0x0C
    int nMinDurability;                     // 0x10
    int nMaxDurability;                     // 0x14
    int nX;                                 // 0x18
    int nY;                                 // 0x1C
    int nItemIndex;                         // 0x20
    unsigned int nItemFlags;                // 0x24
    unsigned int nSeed;                     // 0x28
    unsigned int nItemSeed;                 // 0x2C
    unsigned char nInvPage;                 // 0x30
    unsigned char nEarLevel;                // 0x31
    char szName[61];                        // 0x32
    unsigned short nItemFormat;             // 0x6F
    unsigned int nItemCode;                 // 0x71
};
#pragma pack(pop)

struct D2ItemsTxt
{
    char unk0x00[0x80];
    unsigned int dwCode;                    // 0x80
};

struct Table_1407D2F30;

struct D2DataTablesStrc
{
    char unk0x0[0x258];
    Table_1407D2F30* pItemsLinker;            // 0x258
    char unk0x260[0x1360];
    D2ItemsTxt* pItemsTxt;                  // 0x15C0
    unsigned long long nItemsTxtRecordCount;    // 0x15C8
    char unk0x15D0[0x20];
    unsigned short* pIndexOldToCurrent;     // 0x15F0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nVersion, unsigned int nItemId);   // 0x000000014025BCE0
unsigned int BITMANIP_ReadBits(D2BitBufferStrc* pBuffer, int nBits);   // 0x00000001407CD480
int sub_00000001407D2F30(const Table_1407D2F30* pTable, unsigned int nKey);   // 0x00000001407D2F30

// The helpers below have no call here: the link inlined them (bodies after Iblis-Codex).
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline void BITMANIP_Initialize(D2BitBufferStrc* pBuffer, unsigned char* pBitStream, int nSize)
{
    D2_ASSERT(pBuffer);
    pBuffer->pBuffer = pBitStream;
    pBuffer->nBits = 8 * nSize;
    pBuffer->nPos = pBuffer->nPosBits = 0;
    pBuffer->bFull = 0;
}

inline int BITMANIP_GetSize(D2BitBufferStrc* pBuffer)
{
    return (int)(pBuffer->nPosBits ? pBuffer->nPos + 1 : pBuffer->nPos);
}

inline unsigned int BITMANIP_Read(D2BitBufferStrc* pBuffer, int nBits)
{
    return BITMANIP_ReadBits(pBuffer, nBits);
}

inline int BITMANIP_ReadSigned(D2BitBufferStrc* pBuffer, int nBits)
{
    int nValue = BITMANIP_ReadBits(pBuffer, nBits);
    if (nBits < 32 && ((1 << (nBits - 1)) & nValue))
        nValue |= ~((1 << nBits) - 1);
    return nValue;
}

inline int DATATBLS_GetItemIdFromItemCode(unsigned char nVersion, unsigned int dwCode)
{
    return sub_00000001407D2F30(DATATBLS_GetDataTables(nVersion)->pItemsLinker, dwCode);
}

inline unsigned int ITEMS_CheckIfFlagIsSet(unsigned int dwFlags, unsigned int dwFlag)
{
    return dwFlags & dwFlag;
}

// 0x0000000140313E00
int PLRSAVE_ReadLegacyItemData(unsigned char nVersion, D2SavedItemStrc* pSavedItem, unsigned char* pData)
{
    memset(pSavedItem, 0, sizeof(D2SavedItemStrc));

    D2BitBufferStrc tBitBuffer;
    BITMANIP_Initialize(&tBitBuffer, pData, 0x40);

    const unsigned int nItemFlags = BITMANIP_Read(&tBitBuffer, 32);
    pSavedItem->nItemFlags = nItemFlags;

    if (ITEMS_CheckIfFlagIsSet(nItemFlags, 0x100000))
    {
        if (ITEMS_CheckIfFlagIsSet(nItemFlags, 0x200000))
        {
            const unsigned short nItemFormat = (unsigned char)BITMANIP_Read(&tBitBuffer, 10);
            pSavedItem->nItemFormat = nItemFormat;
            pSavedItem->nBodyLoc = BITMANIP_Read(&tBitBuffer, 5);
            pSavedItem->nItemLevel = 1;
            pSavedItem->nSpawnType = BITMANIP_Read(&tBitBuffer, 3);
            pSavedItem->nX = (unsigned char)BITMANIP_Read(&tBitBuffer, 5);
            pSavedItem->nY = (unsigned char)BITMANIP_Read(&tBitBuffer, 3);
            pSavedItem->nInvPage = BITMANIP_Read(&tBitBuffer, 8);

            if (ITEMS_CheckIfFlagIsSet(nItemFlags, 0x10000))
            {
                pSavedItem->nItemCode = 0x20726165;
                pSavedItem->nItemIndex = BITMANIP_Read(&tBitBuffer, 3);
                pSavedItem->nEarLevel = BITMANIP_Read(&tBitBuffer, 8);

                const unsigned int nNameLength = nItemFormat > 0x61 ? 61 : 16;
                const long long nCharBits = nItemFormat > 0x61 ? 8 : 7;
                for (unsigned int i = 0; i < nNameLength; ++i)
                {
                    pSavedItem->szName[i] = BITMANIP_Read(&tBitBuffer, (int)(7 + (unsigned long long)(nItemFormat > 0x61)));
                }
            }
            else
            {
                pSavedItem->nItemCode = BITMANIP_Read(&tBitBuffer, 32);
            }
        }
        else
        {
            pSavedItem->nItemFormat = (unsigned char)BITMANIP_Read(&tBitBuffer, 10);
            pSavedItem->nItemCode = BITMANIP_Read(&tBitBuffer, 32);
            pSavedItem->nBodyLoc = BITMANIP_Read(&tBitBuffer, 5);
            pSavedItem->nSocketedItems = BITMANIP_Read(&tBitBuffer, 3);
            pSavedItem->nItemLevel = (unsigned char)BITMANIP_Read(&tBitBuffer, 12);
            pSavedItem->nSpawnType = BITMANIP_Read(&tBitBuffer, 3);
            pSavedItem->nItemQuality = BITMANIP_Read(&tBitBuffer, 4);
            pSavedItem->nQuantity = BITMANIP_ReadSigned(&tBitBuffer, 20);
            pSavedItem->nMinDurability = (unsigned char)BITMANIP_Read(&tBitBuffer, 8);
            pSavedItem->nMaxDurability = (unsigned char)BITMANIP_Read(&tBitBuffer, 8);
            pSavedItem->nX = (unsigned char)BITMANIP_Read(&tBitBuffer, 5);
            pSavedItem->nY = (unsigned char)BITMANIP_Read(&tBitBuffer, 3);
            pSavedItem->nItemIndex = BITMANIP_ReadSigned(&tBitBuffer, 10);
            pSavedItem->nSeed = BITMANIP_Read(&tBitBuffer, 32);
            pSavedItem->nItemSeed = BITMANIP_Read(&tBitBuffer, 32);
            pSavedItem->nInvPage = BITMANIP_Read(&tBitBuffer, 8);
        }

        pSavedItem->nItemId = DATATBLS_GetItemIdFromItemCode(nVersion, pSavedItem->nItemCode);
        return BITMANIP_GetSize(&tBitBuffer);
    }

    // Codex sets nItemFormat to 0 here; the memset above already did, and D2R has no store.
    if (ITEMS_CheckIfFlagIsSet(nItemFlags, 0x10000))
    {
        pSavedItem->nBodyLoc = BITMANIP_Read(&tBitBuffer, 5);
        pSavedItem->nItemLevel = 1;
        BITMANIP_ReadSigned(&tBitBuffer, 10);
        pSavedItem->nItemId = DATATBLS_GetItemIdFromItemCode(nVersion, 0x20726165);
        pSavedItem->nSpawnType = BITMANIP_Read(&tBitBuffer, 3);
        pSavedItem->nX = (unsigned char)BITMANIP_Read(&tBitBuffer, 5);
        pSavedItem->nY = (unsigned char)BITMANIP_Read(&tBitBuffer, 3);
        pSavedItem->nItemIndex = BITMANIP_ReadSigned(&tBitBuffer, 10);
        pSavedItem->nInvPage = BITMANIP_Read(&tBitBuffer, 8);
        pSavedItem->nEarLevel = BITMANIP_Read(&tBitBuffer, 8);

        const unsigned int nNameLength = pSavedItem->nItemFormat > 0x61 ? 61 : 16;
        const long long nCharBits = pSavedItem->nItemFormat > 0x61 ? 8 : 7;
        for (unsigned int i = 0; i < nNameLength; ++i)
        {
            pSavedItem->szName[i] = BITMANIP_Read(&tBitBuffer, (int)(7 + (unsigned long long)(pSavedItem->nItemFormat > 0x61)));
            if (!pSavedItem->szName[i])
                break;
        }

        pSavedItem->nItemCode = 0x20726165;
        return 25;
    }

    pSavedItem->nBodyLoc = BITMANIP_Read(&tBitBuffer, 5);
    pSavedItem->nSocketedItems = BITMANIP_Read(&tBitBuffer, 3);
    pSavedItem->nItemLevel = (unsigned char)BITMANIP_Read(&tBitBuffer, 12);
    const int nItemId = BITMANIP_ReadSigned(&tBitBuffer, 10);
    pSavedItem->nSpawnType = BITMANIP_Read(&tBitBuffer, 3);
    pSavedItem->nItemQuality = BITMANIP_Read(&tBitBuffer, 4);
    pSavedItem->nQuantity = BITMANIP_ReadSigned(&tBitBuffer, 20);
    pSavedItem->nMinDurability = (unsigned char)BITMANIP_Read(&tBitBuffer, 8);
    pSavedItem->nMaxDurability = (unsigned char)BITMANIP_Read(&tBitBuffer, 8);
    pSavedItem->nX = (unsigned char)BITMANIP_Read(&tBitBuffer, 5);
    pSavedItem->nY = (unsigned char)BITMANIP_Read(&tBitBuffer, 3);
    pSavedItem->nItemIndex = BITMANIP_ReadSigned(&tBitBuffer, 10);
    pSavedItem->nSeed = BITMANIP_Read(&tBitBuffer, 32);
    pSavedItem->nItemSeed = BITMANIP_Read(&tBitBuffer, 32);
    pSavedItem->nInvPage = BITMANIP_Read(&tBitBuffer, 8);

    if (nItemId >= 0)
    {
        // DATATBLS_MapOldItemIndexToCurrent, inlined. Out of range it gives -1, which finds no record; nItemCode is
        // still 0 from the memset there, so the original only stores the -1.
        D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
        if ((unsigned long long)(long long)nItemId >= pDataTables->nItemsTxtRecordCount)
        {
            pSavedItem->nItemId = -1;
            return 25;
        }

        pSavedItem->nItemId = pDataTables->pIndexOldToCurrent[nItemId];

        D2ItemsTxt* pItemsTxtRecord = DATATBLS_GetItemsTxtRecord(nVersion, pSavedItem->nItemId);
        if (pItemsTxtRecord)
        {
            pSavedItem->nItemCode = pItemsTxtRecord->dwCode;
            return 25;
        }
    }

    pSavedItem->nItemCode = 0;
    pSavedItem->nItemId = -1;
    return 25;
}
