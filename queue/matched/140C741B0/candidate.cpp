using U64=unsigned long long;
U64 sub_000000014005FAB0(const char*,U64); // 0x000000014005FAB0
struct LootFilterNamed;
struct LootFilterString;
bool sub_0000000140119890_SetName(LootFilterNamed* pNamed, const LootFilterString* pName);   // 0x0000000140119890
struct Input_140C6BD90;
void sub_0000000140C6BD90(Input_140C6BD90* p);   // 0x0000000140C6BD90
struct Screen_140C742B0;
void sub_0000000140C742B0(Screen_140C742B0* pThis);   // 0x0000000140C742B0
struct Widget;
struct WidgetEvent { U64 nTarget; U64 nAction; };
void sub_0000000140C6BB70(Widget*,WidgetEvent*);   // 0x0000000140C6BB70
struct Object_140C4D2B0;
void sub_0000000140C4DE00(Object_140C4D2B0* pObject);   // 0x0000000140C4DE00

struct FilterList_140C741B0
{
    char* pData;                            // 0x00 (0x108-byte filters)
    U64 nCount;                             // 0x08
};
struct Filters_140C741B0
{
    char pad00[8];
    FilterList_140C741B0* pList;            // 0x08
};
struct NameInput_140C741B0
{
    char pad000[0x558];
    char tName[8];                          // 0x558
    void* p560;                             // 0x560
};

struct LootFilterModal_140C741B0
{
    char pad000[0x1A0];
    Object_140C4D2B0* pRow;                 // 0x1A0
    Filters_140C741B0* pFilters;            // 0x1A8
    char pad1B0[0x1B8 - 0x1B0];
    NameInput_140C741B0* pNameInput;        // 0x1B8
    char pad1C0[0x1C8 - 0x1C0];
    U64 nSelected;                          // 0x1C8

    void OnMessage(WidgetEvent* pEvent);
};

// 0x0000000140C741B0
void LootFilterModal_140C741B0::OnMessage(WidgetEvent* pEvent)
{
    if (pEvent->nTarget == sub_000000014005FAB0("ootFilterModalMessage", 0xaf64014c86022b6bull))
    {
        switch (pEvent->nAction)
        {
        case 0xac35b2f154a4bcb9ull:
            sub_0000000140C742B0((Screen_140C742B0*)this);
            break;
        case 0xca1d9bb829d48acdull:
        {
            NameInput_140C741B0* pInput = pNameInput;
            if (pInput && pInput->p560)
            {
                FilterList_140C741B0* pList = pFilters->pList;
                if (pList && nSelected < pList->nCount
                    && sub_0000000140119890_SetName((LootFilterNamed*)(pList->pData + nSelected * 0x108), (const LootFilterString*)pInput->tName)
                    && pRow)
                {
                    sub_0000000140C4DE00(pRow);
                    sub_0000000140C6BD90((Input_140C6BD90*)this);
                }
            }
            break;
        }
        }
    }
    else
    {
        sub_0000000140C6BB70((Widget*)this, pEvent);
    }
}
