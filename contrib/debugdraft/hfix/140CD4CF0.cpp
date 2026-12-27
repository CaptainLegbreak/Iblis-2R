// Written from the disassembly by a translator (chat 2d-8osc); names without a source are placeholders.
#include "D2Assert.h"

struct D2GameStrc;
struct D2InventoryStrc;
struct ItemData;
struct Object_140C07050_1;
struct Object_140C6BB50;
struct Object_140C9ED20;
struct Object_140CD4CF0;
struct Object_140CD4CF0_1;
struct Object_140CD4CF0_2;
struct Object_140CD4CF0_3;
struct Object_140CD4CF0_4;
struct Object_140CD4CF0_5;
struct Object_140CD4CF0_6;
struct Object_140CD4CF0_7;
struct Object_140CFD410;
struct Object_140D0CBA0_2;
struct Object_140D12A70_2;
struct Object_140D37CB0_2;
struct Object_140D6A5B0_2;
struct UNIT;
struct Object_140CD4CF0_7
{
    char _unk0x00[0x18];
};
struct Object_140CD4CF0_6
{
    void* _unk0x00[4];
};
struct Object_140CD4CF0_5
{
    void* _unk0x00[4];
};
struct Object_140CD4CF0_4
{
    void* _unk0x00[4];
};
struct Object_140CD4CF0_3
{
    void* _unk0x00[3];
};
struct Object_140CD4CF0_2
{
    void* _unk0x00[3];
};
struct Object_140CD4CF0_1
{
    void* _unk0x00[4];
};
struct Object_140CD4CF0
{
    void* _unk0x00[4];
};
struct Object_140CFD410
{
    void* _unk0x00[3];
};
struct ItemData
{
    char _unk0x00[0x9C];
    unsigned char nA4;                      // 0x9C
};

void* sub_000000014048CC30(void*);   // 0x000000014048CC30
void sub_000000014048CCE0(void*);   // 0x000000014048CCE0
void* sub_000000014048D3C0(void*);   // 0x000000014048D3C0
// iblis: differs a placeholder: the class name of an earlier unit is not the function's name
void* sub_000000014048D490(void*);   // 0x000000014048D490
// iblis: differs a placeholder: the class name of an earlier unit is not the function's name
void sub_000000014048D5D0(void*, void*);   // 0x000000014048D5D0
int StatsGetState(UNIT*, int);   // 0x00000001409D1C80
int UnitGetClassEx(UNIT*, char const*, int);   // 0x00000001409F3E10
D2InventoryStrc* UnitGetInventoryEx(UNIT*, char const*, int);   // 0x00000001409F4B40
ItemData* UnitGetItemData(UNIT*);   // 0x00000001409F4C50
// iblis: differs the class name of a placeholder constructor is not the function's name
void sub_00000001409F8860(void*, int);   // 0x00000001409F8860
UNIT* INVENTORY_GetFirstItem(D2InventoryStrc const*);   // 0x0000000140A6F520
void* sub_0000000140A72320(UNIT*);   // 0x0000000140A72320
void* sub_0000000140C07050(UNIT*, int, Object_140C07050_1*, int, int, int, int, int, int, int, int);   // 0x0000000140C07050
void* AdvancedStashGetItem(void*, int);   // 0x0000000140C6BA90
bool sub_0000000140C6BB50(Object_140C6BB50*);   // 0x0000000140C6BB50
bool sub_0000000140C6BD10(void*, void*);   // 0x0000000140C6BD10
void* SUNIT_GetServerUnit(Object_140C9ED20*, int, int);   // 0x0000000140C99C80
D2GameStrc* SUNIT_GetGameFromUnit(UNIT*);   // 0x0000000140C9CF50
void* sub_0000000140CFC9D0(void*, void*);   // 0x0000000140CFC9D0
void* sub_0000000140CFD410(Object_140CFD410*, void*, void*, void*);   // 0x0000000140CFD410
void* sub_0000000140CFDF50(void*);   // 0x0000000140CFDF50
void* sub_0000000140CFE080(void*);   // 0x0000000140CFE080
void* sub_0000000140CFE460(void*, void*, void*, void*, void*);   // 0x0000000140CFE460
void* sub_0000000140CFF050(void*, void*, void*, void*, void*);   // 0x0000000140CFF050
void* sub_0000000140D02680(void*, void*, void*, void*);   // 0x0000000140D02680
void* sub_0000000140D03450(void*, void*, void*, void*, void*);   // 0x0000000140D03450
void* sub_0000000140D06CA0(void*, void*);   // 0x0000000140D06CA0
void* sub_0000000140D09210(void*, void*, void*, void*, void*);   // 0x0000000140D09210
void* sub_0000000140D0B340(void*);   // 0x0000000140D0B340
void sub_0000000140D0B8F0(void*);   // 0x0000000140D0B8F0
void sub_0000000140D0BF70(void*);   // 0x0000000140D0BF70
int sub_0000000140D0CBA0(Object_140D0CBA0_2*);   // 0x0000000140D0CBA0
int sub_0000000140D12A70(Object_140D12A70_2*);   // 0x0000000140D12A70
int sub_0000000140D37CB0(Object_140D37CB0_2*);   // 0x0000000140D37CB0
void sub_0000000140D56DF0(void*, void*, void*);   // 0x0000000140D56DF0
int sub_0000000140D6A5B0(Object_140D6A5B0_2*);   // 0x0000000140D6A5B0
void sub_0000000140D755E0(void*);   // 0x0000000140D755E0
void* sub_0000000140D76290(void*);   // 0x0000000140D76290
void* sub_0000000140D76400(void*);   // 0x0000000140D76400

// 0x0000000140CD4CF0
int sub_0000000140CD4CF0(Object_140C9ED20* pArg1, UNIT* pArg2, int nArg3, int nArg4)
{
    UNIT* pLocal1 = (UNIT*)SUNIT_GetServerUnit(pArg1, 0, nArg3);
    UNIT* pLocal2 = (UNIT*)SUNIT_GetServerUnit(pArg1, 0, nArg4);
    if (!pLocal1 || !pLocal2)
    {
        Object_140CD4CF0 tLocal3;
        return sub_0000000140D37CB0((Object_140D37CB0_2*)sub_0000000140D03450(&tLocal3, &pArg1, &pArg2, &nArg4, &nArg3));
    }
    if (!StatsGetState(pLocal1, 209) || !StatsGetState(pLocal2, 209))
    {
        Object_140CD4CF0_1 tLocal4;
        return sub_0000000140D6A5B0((Object_140D6A5B0_2*)sub_0000000140D09210(&tLocal4, &pArg1, &pArg2, &nArg3, &nArg4));
    }
    Object_140CD4CF0_2 tLocal5;
    sub_000000014048CC30(&tLocal5);
    Object_140CFD410 tLocal6;
    sub_0000000140D0B340(&tLocal6);
    Object_140CD4CF0_3 tLocal7;
    Object_140CD4CF0_4 tLocal8;
    sub_0000000140CFC9D0(&tLocal8, sub_0000000140D02680(&tLocal7, &pArg2, &tLocal5, &tLocal6));
    D2InventoryStrc* pLocal9 = UnitGetInventoryEx(pLocal2, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Player\\PlrMsg.cpp", 0xD33);
    for (UNIT* pLocal10 = INVENTORY_GetFirstItem((D2InventoryStrc const*)pLocal9); pLocal10; pLocal10 = (UNIT*)sub_0000000140A72320(pLocal10))
    {
        if (!sub_0000000140C6BB50((Object_140C6BB50*)pLocal10))
            continue;
        int nLocal11 = UnitGetClassEx(pLocal10, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Player\\PlrMsg.cpp", 0xD3B);
        unsigned char nLocal12 = 0;
        UNIT* targetItem = (UNIT*)AdvancedStashGetItem(pLocal1, nLocal11);
        if (!targetItem)
        {
            nLocal12 = 1;
            D2GameStrc* pLocal13 = SUNIT_GetGameFromUnit(pArg2);
            targetItem = (UNIT*)sub_0000000140C07050(pArg2, nLocal11, (Object_140C07050_1*)pLocal13, 0, 2, 1, 1, 1, 0, 0, 0);
#line 3398 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Player\\PlrMsg.cpp"
            D2_ASSERT(targetItem);
            if (!targetItem)
            {
                Object_140CD4CF0_5 tLocal14;
                int nLocal15 = sub_0000000140D0CBA0((Object_140D0CBA0_2*)sub_0000000140CFE460(&tLocal14, &pArg1, &pArg2, &nArg3, &nArg4));
                sub_0000000140D0B8F0(&tLocal8);
                sub_0000000140D0BF70(&tLocal6);
                sub_000000014048CCE0(&tLocal5);
                return nLocal15;
            }
            sub_000000014048D5D0(&tLocal5, &targetItem);
            if (!sub_0000000140C6BD10(pLocal1, targetItem))
            {
                Object_140CD4CF0_6 tLocal16;
                int nLocal17 = sub_0000000140D12A70((Object_140D12A70_2*)sub_0000000140CFF050(&tLocal16, &pArg1, &pArg2, &nArg3, &nArg4));
                sub_0000000140D0B8F0(&tLocal8);
                sub_0000000140D0BF70(&tLocal6);
                sub_000000014048CCE0(&tLocal5);
                return nLocal17;
            }
        }
        ItemData* sourceItemData = UnitGetItemData(pLocal10);
        ItemData* destItemData = UnitGetItemData(targetItem);
#line 3416 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Player\\PlrMsg.cpp"
        D2_ASSERT(sourceItemData && destItemData);
        sub_0000000140CFD410(&tLocal6, &pLocal10, &pLocal2, &sourceItemData->nA4);
        if (!nLocal12)
            sub_0000000140CFD410(&tLocal6, &targetItem, &pLocal1, &destItemData->nA4);
        if ((unsigned int)(destItemData->nA4 + sourceItemData->nA4) > 99)
        {
            unsigned char nLocal18 = (unsigned char)(99 - destItemData->nA4);
            destItemData->nA4 = 99;
            sourceItemData->nA4 -= nLocal18;
        }
        else
        {
            unsigned char nLocal19 = sourceItemData->nA4;
            destItemData->nA4 += nLocal19;
            sourceItemData->nA4 = 0;
        }
    }
    void* pLocal20;
    sub_0000000140D06CA0(&pLocal20, &pArg1);
    Object_140CD4CF0_2* pLocal21 = &tLocal5;
    void** pLocal22 = (void**)sub_000000014048D3C0(pLocal21);
    for (void** pLocal23 = (void**)sub_000000014048D490(pLocal21); pLocal22 != pLocal23; ++pLocal22)
    {
        void* pLocal24 = *pLocal22;
        sub_0000000140D56DF0(&pLocal20, pLocal1, pLocal24);
    }
    Object_140CFD410* pLocal25 = &tLocal6;
    Object_140CD4CF0_7* pLocal26 = (Object_140CD4CF0_7*)sub_0000000140D76290(pLocal25);
    for (Object_140CD4CF0_7* pLocal27 = (Object_140CD4CF0_7*)sub_0000000140D76400(pLocal25); pLocal26 != pLocal27; ++pLocal26)
    {
        Object_140CD4CF0_7* pLocal28 = pLocal26;
        void* pLocal29 = *(void**)sub_0000000140CFE080(pLocal28);
        void* pLocal30 = *(void**)sub_0000000140CFDF50(pLocal28);
        sub_0000000140D56DF0(&pLocal20, pLocal30, pLocal29);
    }
    sub_00000001409F8860(pLocal1, 1);
    sub_00000001409F8860(pLocal2, 1);
    sub_0000000140D755E0(&tLocal8);
    int nLocal31 = 0;
    sub_0000000140D0B8F0(&tLocal8);
    sub_0000000140D0BF70(&tLocal6);
    sub_000000014048CCE0(&tLocal5);
    return nLocal31;
}
