typedef unsigned char uint8_t;

extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Record_1400670E0
{
    char _unk0x00[0x36];
    unsigned short wNameStr;                // 0x36
};

struct Record_14026CC70
{
    char _unk0x00[0x02];
    unsigned short wNameStr;                // 0x02
};

Record_1400670E0* sub_00000001400670E0(uint8_t nVersion, int nId);   // 0x00000001400670E0
unsigned short sub_000000014016DC30(int nHerald);   // 0x000000014016DC30
Record_14026CC70* sub_000000014026CC70(uint8_t nVersion, int nIndex);   // 0x000000014026CC70
void* sub_0000000140477C70(unsigned short wKey, void* pDefault);   // 0x0000000140477C70
extern void* g_00000001419018F8;   // 0x00000001419018F8

#pragma pack(push, 1)
struct Source_140116230
{
    char _unk0x00[0x03];
    short nMonsterId;                       // 0x03
    char _unk0x05[0x10 - 0x05];
    unsigned long long nKind;               // 0x10
    char _unk0x18[0x20 - 0x18];
    unsigned short nIndex;                  // 0x20
};
#pragma pack(pop)

// Skips a leading "[xx]" tag: the text after the last ']' when a '[' stands three characters before it.
static __forceinline const char* SkipTag_140116230(const char* szText)
{
    unsigned long long n = strlen(szText);
    while (n && szText[n] != ']')
        --n;
    if (szText[n] == ']' && n >= 3 && szText[n - 3] == '[')
        return szText + n + 1;
    return szText;
}

// Gives the name of what an entry refers to (a monster, a record of 0x14026CC70's table, or a herald) and the string
// id of its label; false when the record is missing.
// 0x0000000140116230
bool sub_0000000140116230(Source_140116230* pSource, uint8_t nVersion, unsigned short* pLabel, const char** pszName)
{
    switch (pSource->nKind)
    {
    case 2:
    {
        int nIndex = pSource->nIndex;
        *pLabel = 0xE40;
        *pszName = SkipTag_140116230((const char*)sub_0000000140477C70(sub_000000014016DC30(nIndex), g_00000001419018F8));
        return true;
    }
    case 1:
    {
        int nIndex = pSource->nIndex;
        *pLabel = 0xE40;
        Record_14026CC70* pRecord = sub_000000014026CC70(nVersion, nIndex);
        if (!pRecord)
            return false;
        *pszName = SkipTag_140116230((const char*)sub_0000000140477C70(pRecord->wNameStr, g_00000001419018F8));
        return true;
    }
    case 0:
    default:
    {
        Record_1400670E0* pRecord = sub_00000001400670E0(nVersion, pSource->nMonsterId);
        if (!pRecord)
            return false;
        void* pDefault = g_00000001419018F8;
        *pLabel = 0xE3F;
        *pszName = SkipTag_140116230((const char*)sub_0000000140477C70(pRecord->wNameStr, pDefault));
        return true;
    }
    }
}
