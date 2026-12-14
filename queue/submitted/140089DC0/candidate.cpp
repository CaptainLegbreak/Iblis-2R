struct Callback_140528150
{
    int nId;                                    // 0x00
    bool (*pfnCallback)();                      // 0x08
};

extern Callback_140528150 g_0000000141A44E40[4];   // 0x0000000141A44E40
extern Callback_140528150 g_0000000141A44E80[13];   // 0x0000000141A44E80

void sub_0000000140089B40(int nId, bool (*pfnCallback)());   // 0x0000000140089B40
void sub_0000000140655FD0();   // 0x0000000140655FD0
void sub_0000000140528150();   // 0x0000000140528150

// Registers each callback of a table by id; level 0 and 1 also run the setup steps and register the two shared tables.
// 0x0000000140089DC0
void sub_0000000140089DC0(const void* pTable, int nCount, int nFlags)
{
    const Callback_140528150* pEntry = static_cast<const Callback_140528150*>(pTable);
    for (unsigned int i = 0; i < (unsigned int)nCount; ++i)
    {
        sub_0000000140089B40(pEntry->nId, pEntry->pfnCallback);
        ++pEntry;
    }
    switch (nFlags)
    {
    case 0:
        sub_0000000140655FD0();
    case 1:
        sub_0000000140528150();
        sub_0000000140089DC0(g_0000000141A44E80, 13, 2);
        sub_0000000140089DC0(g_0000000141A44E40, 4, 2);
        break;
    }
}
