struct sub_00000001408D4B50_Vec2
{
    float x;
    float y;
};

struct sub_00000001408D4B50_Entry
{
    sub_00000001408D4B50_Vec2 vPos;
    unsigned char pad8[0x28];
};

struct sub_00000001408D4B50_Slot
{
    sub_00000001408D4B50_Entry* pEntries;
    unsigned long long nEntries;
    unsigned char pad10[0xC08];
};

struct sub_00000001408D4B50_Out
{
    unsigned char pad0[8];
    sub_00000001408D4B50_Vec2* pValues;
};

struct FixedVector_1408CEB60;
extern FixedVector_1408CEB60 g_000000014208E1D0;   // 0x000000014208E1D0
extern int g_0000000141F70410;   // 0x0000000141F70410

// 0x00000001408D4B50
void sub_00000001408D4B50(void* pThis, sub_00000001408D4B50_Out** ppOut)
{
    sub_00000001408D4B50_Vec2* pValues = (*ppOut)->pValues;
    sub_00000001408D4B50_Slot* pSlot = (sub_00000001408D4B50_Slot*)((char*)&g_000000014208E1D0) + g_0000000141F70410;
    sub_00000001408D4B50_Entry* pEnd = pSlot->pEntries + pSlot->nEntries;
    for (sub_00000001408D4B50_Entry* p = pSlot->pEntries; p != pEnd; ++p)
        *pValues++ = p->vPos;
}
