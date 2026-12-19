// Fills a name entry: records the slot for the index, copies the info's id, takes the slot's value, and copies the
// name (or, with none given, the string looked up by the slot's string key) truncated to 299 characters.
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
extern "C" unsigned long long strlen(const char* szText);
#pragma intrinsic(strlen)

void* sub_00000001404C3B50(unsigned short wKey, void* pDefault);   // 0x00000001404C3B50

extern unsigned char g_0000000141EDB028[];   // 0x0000000141EDB028
extern void* g_00000001419F0968;   // 0x00000001419F0968

struct Slot_140184030
{
    unsigned short wNameKey;                // 0x00
    unsigned short wValue;                  // 0x02
};

struct Info_140184030
{
    unsigned short wId;                     // 0x00
    Slot_140184030 aSlots[1];               // 0x02
};


struct NameEntry_140184030
{
    unsigned short wId;                     // 0x000
    char szName[0x12B];                     // 0x002
    bool b12D;                              // 0x12D
    unsigned short wValue;                  // 0x12E
    char _unk0x130[3];
    unsigned char nSlot;                    // 0x133
    int nState;                             // 0x134
};

// 0x0000000140184030
void sub_0000000140184030(NameEntry_140184030* pEntry, unsigned char nSlot, int nIndex, const Info_140184030* pInfo,
    const char* szName)
{
    g_0000000141EDB028[nIndex] = nSlot;
    pEntry->wId = pInfo->wId;
    pEntry->nSlot = nSlot;
    unsigned short wValue = pInfo->aSlots[nSlot].wValue;
    if (!szName)
        szName = (const char*)sub_00000001404C3B50(pInfo->aSlots[nSlot].wNameKey, g_00000001419F0968);
    unsigned long long nLength = strlen(szName);
    unsigned long long nCopy = nLength < 0x12B ? nLength : 0x12B;
    memcpy(pEntry->szName, szName, nCopy);
    pEntry->szName[nCopy] = 0;
    pEntry->wValue = wValue;
    pEntry->b12D = false;
    pEntry->nState = 3;
}
