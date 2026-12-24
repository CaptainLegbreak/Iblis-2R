// Sets the flag g_0000000141DE56A5; when clearing it, closes the current entry g_0000000141DEACA0 through
// 0x1400F0710 if it is listed in g_0000000141D23060 with state 1.
#pragma pack(push, 4)
struct Entry_1405A1630
{
    char pad00[0x0C];
    void* pKey;                                 // 0x0C
    char aUnk14[0x3c - 0x14];
    int nState;                                 // 0x3C
};
#pragma pack(pop)

extern void* g_0000000141DEACA0;   // 0x0000000141DEACA0
extern Entry_1405A1630** g_0000000141D23060;   // 0x0000000141D23060
extern unsigned long long g_0000000141D23068;  // 0x0000000141D23068
extern bool g_0000000141DE56A5;   // 0x0000000141DE56A5
void sub_00000001400F0710(void* pOwner, int nArg1, int nArg2, int nReason);   // 0x00000001400F0710
// The third argument is never set at any call site (LTCG dropped it, build/ltcg_dropped_args.json); its value here is a placeholder.

// 0x0000000140121650
void sub_0000000140121650(bool bValue)
{
    if (!bValue && g_0000000141DEACA0)
    {
        Entry_1405A1630** ppEnd = g_0000000141D23060 + g_0000000141D23068;
        for (Entry_1405A1630** pp = g_0000000141D23060; pp != ppEnd; ++pp)
        {
            if ((*pp)->pKey == g_0000000141DEACA0)
            {
                if ((*pp)->nState == 1)
                {
                    sub_00000001400F0710(g_0000000141DEACA0, 0, 0, 0x19);
                    g_0000000141DEACA0 = nullptr;
                }
                break;
            }
        }
    }
    g_0000000141DE56A5 = bValue;
}
