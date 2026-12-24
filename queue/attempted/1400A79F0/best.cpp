typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct D2ItemDataStrc
{
    int dwQualityNo;                        // 0x00
    char _unk0x04[0x34 - 0x04];
    int fileIndex;                          // 0x34
};

struct Unit
{
    int type;                               // 0x00
    uint32_t dwClassId;                     // 0x04
    char _unk0x08[0x10 - 0x08];
    D2ItemDataStrc* pItemData;              // 0x10
    char _unk0x18[0x1BD - 0x18];
    uint8_t tableIndex;                     // 0x1BD
};

struct Record_140214DE0
{
    char _unk0x00[0x134];
    short nLightRadius;                     // 0x134
    char _unk0x136[0x138 - 0x136];
    uint8_t nLightColor;                    // 0x138
};

struct Record_14008A1A0
{
    char _unk0x00[0x88];
    short nLightRadius;                     // 0x88
    char _unk0x8A[0x94 - 0x8A];
    uint8_t nLightColor;                    // 0x94
};

struct Record_14008A210
{
    char _unk0x00[0x86];
    short nLightRadius;                     // 0x86
    char _unk0x88[0x94 - 0x88];
    uint8_t nLightColor;                    // 0x94
};

Record_140214DE0* sub_0000000140214DE0(uint8_t nVersion, uint32_t nIndex);   // 0x0000000140214DE0
Record_14008A1A0* sub_000000014008A1A0(uint8_t nVersion, int nId);   // 0x000000014008A1A0
Record_14008A210* sub_000000014008A210(uint8_t nVersion, int nId);   // 0x000000014008A210
void* sub_00000001400F0180(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180
// iblis: differs the call's result, the sound it started, is read here

#pragma pack(push, 1)
struct Entry_1405A1630
{
    int n00;                                // 0x00
    int nRecord;                            // 0x04
    int n08;                                // 0x08
    void* pKey;                             // 0x0C
    char aUnk14[0x24 - 0x14];
    int n24;                                // 0x24
};
#pragma pack(pop)

extern Entry_1405A1630** g_0000000141D23060;   // 0x0000000141D23060
extern unsigned long long g_0000000141D23068;  // 0x0000000141D23068

inline int GetQuality(Unit* pItem)
{
    if (pItem && pItem->type == 4 && pItem->pItemData)
        return pItem->pItemData->dwQualityNo;
    return 0;
}

inline int GetFileIndex(Unit* pItem)
{
    if (pItem && pItem->type == 4 && pItem->pItemData)
        return pItem->pItemData->fileIndex;
    return -1;
}

template <typename T>
__forceinline void TakeLight(T* pRecord, int& nRadius, int& nColor)
{
    if (pRecord && pRecord->nLightRadius > 0)
    {
        if (pRecord->nLightColor)
            nColor = pRecord->nLightColor;
        nRadius = pRecord->nLightRadius;
    }
}

// Restarts an item's light: the base item's radius and colour, or its unique's or set's when it has them; stops the
// old light, starts the new one and gives its entry a duration of 180.
// 0x00000001400A79F0
void sub_00000001400A79F0(Unit* pItem)
{
    int nRadius = 0;
    int nColor = 12;
    uint8_t nVersion = !pItem ? 0 : pItem->tableIndex;
    Record_140214DE0* pItemsTxt = sub_0000000140214DE0(nVersion, !pItem ? -1 : pItem->dwClassId);
    TakeLight(pItemsTxt, nRadius, nColor);

    if (GetQuality(pItem) == 7)
    {
        if (GetFileIndex(pItem) >= 0)
        {
            TakeLight(sub_000000014008A1A0(nVersion, GetFileIndex(pItem)), nRadius, nColor);
        }
    }
    else if (GetQuality(pItem) == 5)
    {
        TakeLight(sub_000000014008A210(nVersion, GetFileIndex(pItem)), nRadius, nColor);
    }

    sub_00000001400F0180(0xD8, pItem, nullptr, nullptr, false);
    if (nRadius > 0)
    {
        void* pSound = sub_00000001400F0180(nRadius, pItem, (void*)(long long)nColor, nullptr, false);
        if (pSound)
        {
            Entry_1405A1630** ppEnd = g_0000000141D23060 + g_0000000141D23068;
            for (Entry_1405A1630** pp = g_0000000141D23060; pp != ppEnd; ++pp)
            {
                if ((*pp)->pKey == pSound)
                {
                    (*pp)->n24 = 0xB4;
                    break;
                }
            }
        }
    }
}
