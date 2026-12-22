using U64=unsigned long long;
U64 sub_00000001400649B0(const char*,U64); // 0x00000001400649B0
struct LootFilterNamed;
struct LootFilterString;
bool sub_000000014013ECD0_SetName(LootFilterNamed* pNamed, const LootFilterString* pName);   // 0x000000014013ECD0
struct Input_140CEC8A0;
void sub_0000000140CEC8A0(Input_140CEC8A0* p);   // 0x0000000140CEC8A0
struct Screen_140CF7050;
void sub_0000000140CF7050(Screen_140CF7050* pThis);   // 0x0000000140CF7050
struct Widget;
struct WidgetEvent { U64 nTarget; U64 nAction; };
void sub_0000000140CEC680(Widget*,WidgetEvent*);   // 0x0000000140CEC680
struct Object_140CC84C0;
void sub_0000000140CC9010(Object_140CC84C0* pObject);   // 0x0000000140CC9010

struct FilterList_140CF6F50
{
    char* pData;                            // 0x00 (0x108-byte filters)
    U64 nCount;                             // 0x08
};
struct Filters_140CF6F50
{
    char pad00[8];
    FilterList_140CF6F50* pList;            // 0x08
};
struct NameInput_140CF6F50
{
    char pad000[0x558];
    char tName[8];                          // 0x558
    void* p560;                             // 0x560
};

struct LootFilterModal_140CF6F50
{
    char pad000[0x1A0];
    Object_140CC84C0* pRow;                 // 0x1A0
    Filters_140CF6F50* pFilters;            // 0x1A8
    char pad1B0[0x1B8 - 0x1B0];
    NameInput_140CF6F50* pNameInput;        // 0x1B8
    char pad1C0[0x1C8 - 0x1C0];
    U64 nSelected;                          // 0x1C8

    void OnMessage(WidgetEvent* pEvent);
};

// 0x0000000140CF6F50
void LootFilterModal_140CF6F50::OnMessage(WidgetEvent* pEvent)
{
    if (pEvent->nTarget == sub_00000001400649B0("ootFilterModalMessage", 0xaf64014c86022b6bull))
    {
        switch (pEvent->nAction)
        {
        case 0xac35b2f154a4bcb9ull:
            sub_0000000140CF7050((Screen_140CF7050*)this);
            break;
        case 0xca1d9bb829d48acdull:
        {
            NameInput_140CF6F50* pInput = pNameInput;
            if (pInput && pInput->p560)
            {
                FilterList_140CF6F50* pList = pFilters->pList;
                if (pList && nSelected < pList->nCount
                    && sub_000000014013ECD0_SetName((LootFilterNamed*)(pList->pData + nSelected * 0x108), (const LootFilterString*)pInput->tName)
                    && pRow)
                {
                    sub_0000000140CC9010(pRow);
                    sub_0000000140CEC8A0((Input_140CEC8A0*)this);
                }
            }
            break;
        }
        }
    }
    else
    {
        sub_0000000140CEC680((Widget*)this, pEvent);
    }
}
