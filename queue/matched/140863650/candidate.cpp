struct sub_0000000140863650_Vec2
{
    float x;
    float y;
};

struct sub_0000000140863650_Entry
{
    sub_0000000140863650_Vec2 vPos;
    unsigned char pad8[0x28];
};

struct sub_0000000140863650_Slot
{
    sub_0000000140863650_Entry* pEntries;
    unsigned long long nEntries;
    unsigned char pad10[0xC08];
};

struct sub_0000000140863650_Out
{
    unsigned char pad0[8];
    sub_0000000140863650_Vec2* pValues;
};

struct FixedVector_14085D660;
extern FixedVector_14085D660 g_0000000141F9EBC0;   // 0x0000000141F9EBC0
extern int g_0000000141E81170;   // 0x0000000141E81170

// 0x0000000140863650
void sub_0000000140863650(void* pThis, sub_0000000140863650_Out** ppOut)
{
    sub_0000000140863650_Vec2* pValues = (*ppOut)->pValues;
    sub_0000000140863650_Slot* pSlot = (sub_0000000140863650_Slot*)((char*)&g_0000000141F9EBC0) + g_0000000141E81170;
    sub_0000000140863650_Entry* pEnd = pSlot->pEntries + pSlot->nEntries;
    for (sub_0000000140863650_Entry* p = pSlot->pEntries; p != pEnd; ++p)
        *pValues++ = p->vPos;
}
