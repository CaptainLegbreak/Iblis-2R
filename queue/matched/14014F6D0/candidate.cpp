// Fills a name entry: records the slot for the index, copies the info's id, takes the slot's value, and copies the
// name (or, with none given, the string looked up by the slot's string key) truncated to 299 characters.
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
extern "C" unsigned long long strlen(const char* szText);
#pragma intrinsic(strlen)

void* sub_0000000140477C70(unsigned short wKey, void* pDefault);   // 0x0000000140477C70

extern unsigned char g_0000000141DEBDB8[];   // 0x0000000141DEBDB8
extern void* g_00000001419018F8;   // 0x00000001419018F8

// The info is read as rows of two words: row 0 holds the id, the name key of slot n is in row n and its value in
// row n + 1.
struct Row_14014F6D0
{
    unsigned short wFirst;                  // 0x00
    unsigned short wSecond;                 // 0x02
};

// A name of up to 299 characters.
struct Name_14014F6D0
{
    char szText[300];                       // 0x00

    __forceinline void Assign(const char* szName)
    {
        unsigned long long nLength = strlen(szName);
        unsigned long long nCopy = nLength < 299 ? nLength : 299;
        memcpy(szText, szName, nCopy);
        szText[nCopy] = 0;
    }
};

struct NameEntry_14014F6D0
{
    unsigned short wId;                     // 0x000
    Name_14014F6D0 tName;                   // 0x002
    unsigned short wValue;                  // 0x12E
    char _unk0x130[3];
    unsigned char nSlot;                    // 0x133
    int nState;                             // 0x134
};

// 0x000000014014F6D0
void sub_000000014014F6D0(NameEntry_14014F6D0* pEntry, unsigned char nSlot, int nIndex, const Row_14014F6D0* pInfo,
    const char* szName)
{
    g_0000000141DEBDB8[nIndex] = nSlot;
    pEntry->wId = pInfo->wFirst;
    pEntry->nSlot = nSlot;
    unsigned short wValue = pInfo[nSlot + 1].wFirst;
    if (!szName)
        szName = (const char*)sub_0000000140477C70(pInfo[nSlot].wSecond, g_00000001419018F8);
    pEntry->tName.Assign(szName);
    pEntry->wValue = wValue;
    pEntry->tName.szText[299] = 0;
    pEntry->nState = 3;
}

