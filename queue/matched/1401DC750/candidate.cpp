unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

struct Action_1401DC750
{
    char pad0x00[0x10];
    int nButton;                            // 0x10
    char pad0x14[5];
    bool bPressed;                          // 0x19
};
struct Message_1401F6AC0
{
    unsigned long long target;              // 0x00
    unsigned long long action;              // 0x08
    void* data;                             // 0x10
    bool flag;                              // 0x18
};
struct Panel_1401F6AC0;
struct Focus_1401F6AC0
{
    char pad0x00[0x190];
    Panel_1401F6AC0* pFocused;              // 0x190
};
struct UI
{
    void** table;
    char pad[0xB0];
    bool pending;                             // 0xB8
    char pad0xB9[0x17];
    Focus_1401F6AC0* group;                // 0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
void sub_00000001401F3160(Panel_1401F6AC0* pPanel, Message_1401F6AC0* pMessage);   // 0x00000001401F3160

struct Object_1401DD860;
bool sub_00000001401DEF00(Object_1401DD860* pObject);   // 0x00000001401DEF00
struct Unit;
Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
struct Unit_14027D6D0;
struct ItemData_1401DC750
{
    unsigned int nMagic;                    // 0x00
    char pad04[0x3C];
    void* p40;                              // 0x40
};
ItemData_1401DC750* sub_000000014027D6D0(Unit* pUnit);   // 0x000000014027D6D0
// iblis: differs returns the item's record, which this caller checks
struct Name_1401DC750 { void* aWords[8]; };
struct Extra_1401DC750 { char aData[16]; };
int sub_0000000140287D60(Unit* pUnit, Name_1401DC750* pName, Name_1401DC750* pDesc, Extra_1401DC750* pExtra, int* pCount);   // 0x0000000140287D60
void sub_000000014014B910(Name_1401DC750* pName, Name_1401DC750* pDesc, Extra_1401DC750* pExtra, unsigned char nCount);   // 0x000000014014B910
void sub_000000014010F530(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x000000014010F530
char* sub_00000001400D4F90();   // 0x00000001400D4F90
// iblis: differs the registry object, as bytes
void sub_00000001400D7D30(void* pFirst, void* pUnused, void* pSecond);   // 0x00000001400D7D30
// iblis: differs this unit uses the type it needs of it

struct Inventory_1401DC750
{
    char pad000[0x5C4];
    int nUnitId;                            // 0x5C4
    int nUnitType;                          // 0x5C8
};

// Controller button 4 on a focused inventory panel: reads the hovered item's name and description and shows them in
// the item tooltip, playing the open sound. Other messages go to the base panel.
// 0x00000001401DC750
void sub_00000001401DC750(Inventory_1401DC750* pThis, Message_1401F6AC0* pMessage)
{
    if (g_0000000141EBE4B7 && pMessage->target == sub_00000001400649B0("nputMessage", 0xaf64044c86023084ull))
    {
        UI* pUI = g_0000000141EF6910;
        if (!pUI || !pUI->pending)
        {
            Action_1401DC750* pAction = (Action_1401DC750*)pMessage->data;
            if (pUI->group->pFocused == (Panel_1401F6AC0*)pThis
                && pMessage->action == sub_00000001400649B0("ontrollerActionBegin", 0xaf63fe4c86022652ull)
                && pAction->nButton == 4 && pAction->bPressed
                && sub_00000001401DEF00((Object_1401DD860*)pThis))
            {
                Unit* pUnit = nullptr;
                if (pThis->nUnitId != -1 || pThis->nUnitType != 6)
                    pUnit = sub_000000014006DD30(pThis->nUnitId, pThis->nUnitType);
                ItemData_1401DC750* pData = sub_000000014027D6D0(pUnit);
                if (!pData || pData->nMagic != 0x1020304 || !pData->p40)
                {
                    Name_1401DC750 tName;
                    Name_1401DC750 tDesc;
                    Extra_1401DC750 tExtra;
                    int nCount = 0;
                    if (sub_0000000140287D60(pUnit, &tName, &tDesc, &tExtra, &nCount) && nCount > 0)
                    {
                        sub_000000014014B910(&tName, &tDesc, &tExtra, (unsigned char)nCount);
                        sub_000000014010F530(0xEB, nullptr, nullptr, nullptr, false);
                        char* pState = sub_00000001400D4F90();
                        if (g_0000000141EBE4B7)
                            sub_00000001400D7D30(pState + 0x13F4, nullptr, pState + 0xDF40);
                    }
                }
                if (g_0000000141EF6910)
                    g_0000000141EF6910->pending = true;
                return;
            }
        }
    }
    sub_00000001401F3160((Panel_1401F6AC0*)pThis, pMessage);
}
