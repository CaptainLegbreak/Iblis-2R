extern "C" int __cdecl abs(int nValue);
#pragma intrinsic(abs)

struct Entry_141003B90
{
    int nValue;                     // 0x00
    int n04;                        // 0x04
    int n08;                        // 0x08
};
extern Entry_141003B90 g_0000000141D26A58[];   // 0x0000000141D26A58
extern int g_0000000141F64F2C;   // 0x0000000141F64F2C

struct Color_140FCAD50
{
    float fRed;
    float fGreen;
    float fBlue;
};

struct Slot_140FCAD50
{
    Color_140FCAD50 tColor;               // 0x00
    float fPad;                     // 0x0C
};

struct Store_140FCB000
{
    Slot_140FCAD50 aSlots[4];             // 0x00
};
extern Store_140FCB000 g_0000000142091C90;   // 0x0000000142091C90

struct Owner_140FCAD50
{
    unsigned char aUnknown00[0x20];
    Store_140FCB000* pStore;        // 0x20
};

struct Desc_140FCAD50
{
    unsigned char* pItems;          // 0x00
    unsigned int nCount;            // 0x08
    unsigned int nStride;           // 0x0C
};

inline void Fill_140FCAD50(Desc_140FCAD50* pDesc, const Color_140FCAD50& tColor)
{
    for (unsigned int i = 0; i < pDesc->nCount; ++i)
        *(Color_140FCAD50*)(pDesc->pItems + i * pDesc->nStride) = tColor;
}

// Fills every item of the descriptor with the colour picked from the store by the current setting.
// 0x0000000140FCAD50
bool sub_0000000140FCAD50(Owner_140FCAD50* pOwner, Desc_140FCAD50* pDesc)
{
    Store_140FCB000 tStore = pOwner->pStore ? *pOwner->pStore : g_0000000142091C90;
    unsigned int nSlot = (unsigned short)abs(g_0000000141D26A58[g_0000000141F64F2C].nValue) - 1u;
    const Slot_140FCAD50* pSlot = &tStore.aSlots[nSlot];
    Fill_140FCAD50(pDesc, pSlot->tColor);
    return true;
}
