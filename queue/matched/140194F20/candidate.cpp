struct Buffer_1401910A0
{
    void* pData;            // 0x00
    void* pEnd;             // 0x08
    void* pCapacity;        // 0x10
};

struct Slot_1401910A0
{
    int nId;                    // 0x00
    int nCount;                 // 0x04
    int nTotal;                 // 0x08
    int nPad0C;                 // 0x0C
    Buffer_1401910A0 tBuffer;   // 0x10
};

struct Unit;
Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
void sub_0000000140194EB0(void* pUnit, char nType, void* pTarget);   // 0x0000000140194EB0
extern bool g_0000000141E14970;   // 0x0000000141E14970
extern Slot_1401910A0 g_0000000141E14920[2];   // 0x0000000141E14920
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

// 0x0000000140194F20
void sub_0000000140194F20()
{
    if (g_0000000141E14970 && g_0000000141E14920[1].nId == -1 && g_0000000141E14920[0].nId != -1)
    {
        Unit* pTarget = sub_000000014006DD30(g_0000000141E14920[0].nId, 0);
        if (pTarget)
            sub_0000000140194EB0(sub_0000000140073B10(g_PlayerIndex), 8, pTarget);
    }
}
