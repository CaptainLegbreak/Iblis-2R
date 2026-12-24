#pragma pack(push, 4)
struct Entry_1405A1630
{
    int n00;                                    // 0x00
    int nRecord;                                // 0x04
    int n08;                                    // 0x08
    void* pKey;                                 // 0x0C
    char aUnk14[0x3c - 0x14];
    int nState;                                 // 0x3C
};
#pragma pack(pop)

extern Entry_1405A1630** g_0000000141D23060;   // 0x0000000141D23060
extern unsigned long long g_0000000141D23068;  // 0x0000000141D23068
void StopEntry(Entry_1405A1630* pEntry);   // 0x00000001400EE210

extern int g_0000000141C813CC;     // 0x0000000141C813CC
extern int g_0000000141C813E8;     // 0x0000000141C813E8
extern int g_0000000141C813EC;     // 0x0000000141C813EC
extern int g_0000000141C81448;     // 0x0000000141C81448
extern void* g_0000000141C81438;   // 0x0000000141C81438
extern void* g_0000000141C81440;   // 0x0000000141C81440
extern int g_0000000141C8144C;     // 0x0000000141C8144C

// Stops the listed entry that has the key.
static __forceinline void StopByKey_140178AF0(void* pKey)
{
    Entry_1405A1630** pp = g_0000000141D23060;
    Entry_1405A1630** ppEnd = pp + g_0000000141D23068;
    for (; pp != ppEnd; ++pp)
    {
        Entry_1405A1630* pEntry = *pp;
        if (pEntry->pKey == pKey)
        {
            StopEntry(pEntry);
            break;
        }
    }
}

// Clears the state and stops the two entries it holds.
// 0x0000000140178AF0
void sub_0000000140178AF0()
{
    g_0000000141C81448 = 0;
    g_0000000141C813EC = 0;
    g_0000000141C813E8 = 0;
    if (g_0000000141C81440)
    {
        StopByKey_140178AF0(g_0000000141C81440);
        g_0000000141C81440 = nullptr;
    }
    g_0000000141C8144C = 0;
    if (g_0000000141C81438)
    {
        StopByKey_140178AF0(g_0000000141C81438);
        g_0000000141C81438 = nullptr;
    }
    g_0000000141C813CC = 0;
}
