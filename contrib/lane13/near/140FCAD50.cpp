extern "C" int __cdecl abs(int nValue);
#pragma intrinsic(abs)

struct Entry_140F7F8C0
{
    int nValue;                     // 0x00
    int n04;                        // 0x04
    int n08;                        // 0x08
};
extern Entry_140F7F8C0 g_0000000141C37838[];   // 0x0000000141C37838
extern int g_0000000141E75CBC;   // 0x0000000141E75CBC

struct Color_140F46A80
{
    float fRed;
    float fGreen;
    float fBlue;
};

struct Slot_140F46A80
{
    Color_140F46A80 tColor;               // 0x00
    float fPad;                     // 0x0C
};

struct Store_140F46D30
{
    Slot_140F46A80 aSlots[4];             // 0x00
};
extern Store_140F46D30 g_0000000141FA2680;   // 0x0000000141FA2680

struct Owner_140F46A80
{
    unsigned char aUnknown00[0x20];
    Store_140F46D30* pStore;        // 0x20
};

struct Desc_140F46A80
{
    unsigned char* pItems;          // 0x00
    unsigned int nCount;            // 0x08
    unsigned int nStride;           // 0x0C
};

inline void Fill_140F46A80(Desc_140F46A80* pDesc, const Color_140F46A80& tColor)
{
    for (unsigned int i = 0; i < pDesc->nCount; ++i)
        *(Color_140F46A80*)(pDesc->pItems + i * pDesc->nStride) = tColor;
}

// Fills every item of the descriptor with the colour picked from the store by the current setting.
// 0x0000000140F46A80
bool sub_0000000140F46A80(Owner_140F46A80* pOwner, Desc_140F46A80* pDesc)
{
    Store_140F46D30 tStore = pOwner->pStore ? *pOwner->pStore : g_0000000141FA2680;
    unsigned int nSlot = (unsigned short)abs(g_0000000141C37838[g_0000000141E75CBC].nValue) - 1u;
    const Slot_140F46A80* pSlot = &tStore.aSlots[nSlot];
    Fill_140F46A80(pDesc, pSlot->tColor);
    return true;
}
