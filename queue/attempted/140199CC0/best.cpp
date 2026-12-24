unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0

struct Action_140199CC0
{
    char pad0x00[0x10];
    int nButton;                            // 0x10
    char pad0x14[5];
    bool bPressed;                          // 0x19
};
struct Message_1401B3F70
{
    unsigned long long target;              // 0x00
    unsigned long long action;              // 0x08
    void* data;                             // 0x10
    bool flag;                              // 0x18
};
struct Panel_1401B3F70;
struct Focus_1401B3F70
{
    char pad0x00[0x190];
    Panel_1401B3F70* pFocused;              // 0x190
};
struct UI
{
    void** table;
    char pad[0xB0];
    bool pending;                             // 0xB8
    char pad0xB9[0x17];
    Focus_1401B3F70* group;                // 0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
void sub_00000001401B09F0(Panel_1401B3F70* pPanel, Message_1401B3F70* pMessage);   // 0x00000001401B09F0

struct Object_14019AE10;
bool sub_000000014019C680(Object_14019AE10* pObject);   // 0x000000014019C680
struct Unit;
Unit* sub_0000000140067470(int nUnitId, int nUnitType);   // 0x0000000140067470
struct Unit_140236970;
struct ItemData_140199CC0
{
    unsigned int nMagic;                    // 0x00
    char pad04[0x3C];
    void* p40;                              // 0x40
};
ItemData_140199CC0* sub_0000000140236970(Unit* pUnit);   // 0x0000000140236970
// iblis: differs returns the item's record, which this caller checks
struct Name_140199CC0 { void* aWords[8]; };
struct Extra_140199CC0 { char aData[16]; };
int sub_0000000140240DF0(Unit* pUnit, Name_140199CC0* pName, Name_140199CC0* pDesc, Extra_140199CC0* pExtra, int* pCount);   // 0x0000000140240DF0
void sub_0000000140120D50(Name_140199CC0* pName, Name_140199CC0* pDesc, Extra_140199CC0* pExtra, unsigned char nCount);   // 0x0000000140120D50
void sub_00000001400F0180(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180
char* sub_00000001400BD800();   // 0x00000001400BD800
// iblis: differs the registry object, as bytes
void sub_00000001400C0520(void* pFirst, void* pUnused, void* pSecond);   // 0x00000001400C0520
// iblis: differs this unit uses the type it needs of it

struct Inventory_140199CC0
{
    char pad000[0x5C4];
    int nUnitId;                            // 0x5C4
    int nUnitType;                          // 0x5C8
};

// Controller button 4 on a focused inventory panel: reads the hovered item's name and description and shows them in
// the item tooltip, playing the open sound. Other messages go to the base panel.
// 0x0000000140199CC0
void sub_0000000140199CC0(Inventory_140199CC0* pThis, Message_1401B3F70* pMessage)
{
    if (g_0000000141DCF25F && pMessage->target == sub_000000014005FAB0("nputMessage", 0xaf64044c86023084ull))
    {
        UI* pUI = g_0000000141E076A8;
        if (!pUI || !pUI->pending)
        {
            Action_140199CC0* pAction = (Action_140199CC0*)pMessage->data;
            if (pUI->group->pFocused == (Panel_1401B3F70*)pThis
                && pMessage->action == sub_000000014005FAB0("ontrollerActionBegin", 0xaf63fe4c86022652ull)
                && pAction->nButton == 4 && pAction->bPressed
                && sub_000000014019C680((Object_14019AE10*)pThis))
            {
                Unit* pUnit = nullptr;
                if (pThis->nUnitId != -1 || pThis->nUnitType != 6)
                    pUnit = sub_0000000140067470(pThis->nUnitId, pThis->nUnitType);
                ItemData_140199CC0* pData = sub_0000000140236970(pUnit);
                if (!pData || pData->nMagic != 0x1020304 || !pData->p40)
                {
                    Name_140199CC0 tName;
                    Name_140199CC0 tDesc;
                    Extra_140199CC0 tExtra;
                    int nCount = 0;
                    if (sub_0000000140240DF0(pUnit, &tName, &tDesc, &tExtra, &nCount) && nCount > 0)
                    {
                        sub_0000000140120D50(&tName, &tDesc, &tExtra, (unsigned char)nCount);
                        sub_00000001400F0180(0xEB, nullptr, nullptr, nullptr, false);
                        char* pState = sub_00000001400BD800();
                        if (g_0000000141DCF25F)
                            sub_00000001400C0520(pState + 0x13F4, nullptr, pState + 0xDF40);
                    }
                }
                if (g_0000000141E076A8)
                    g_0000000141E076A8->pending = true;
                return;
            }
        }
    }
    sub_00000001401B09F0((Panel_1401B3F70*)pThis, pMessage);
}
