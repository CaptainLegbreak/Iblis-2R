// Unregisters one callback, then the callbacks of two global tables (2 entries each) by id, refreshing after each.

struct Callback_0000000140083290
{
    int nId;                                    // 0x00
    bool (*pfnCallback)();                      // 0x08
};

extern Callback_0000000140083290 g_00000001419D4370;   // 0x00000001419D4370
extern Callback_0000000140083290 g_00000001419D44F0[2];   // 0x00000001419D44F0
extern Callback_0000000140083290 g_00000001419D44A0[2];   // 0x00000001419D44A0

struct Callback_140528150;
extern Callback_140528150 g_0000000141A44E80[13];   // 0x0000000141A44E80
extern Callback_140528150 g_0000000141A44E40[4];   // 0x0000000141A44E40

void sub_0000000140089B40(int nId, bool (*pfnCallback)());   // 0x0000000140089B40
void sub_0000000140655FD0();   // 0x0000000140655FD0
void sub_0000000140528150();   // 0x0000000140528150
void sub_0000000140089DC0(const void* pTable, int nCount, int nFlags);   // 0x0000000140089DC0

inline void Refresh_140083310()
{
    sub_0000000140655FD0();
    sub_0000000140528150();
    sub_0000000140089DC0(g_0000000141A44E80, 13, 2);
    sub_0000000140089DC0(g_0000000141A44E40, 4, 2);
}

// 0x0000000140083310
void sub_0000000140083310()
{
    sub_0000000140089B40(g_00000001419D4370.nId, g_00000001419D4370.pfnCallback);
    Refresh_140083310();
    {
        Callback_0000000140083290* pEntry = g_00000001419D44F0;
        unsigned long long n = 2;
        while (n--)
        {
            sub_0000000140089B40(pEntry->nId, pEntry->pfnCallback);
            ++pEntry;
        }
    }
    Refresh_140083310();
    {
        Callback_0000000140083290* pEntry = g_00000001419D44A0;
        unsigned long long n = 2;
        while (n--)
        {
            sub_0000000140089B40(pEntry->nId, pEntry->pfnCallback);
            ++pEntry;
        }
    }
    Refresh_140083310();
}
