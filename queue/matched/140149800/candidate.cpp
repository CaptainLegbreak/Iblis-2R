#pragma pack(push, 4)
struct Entry_1405A1630
{
    char pad00[0x0C];
    void* pKey;                                 // 0x0C
    char aUnk14[0x3c - 0x14];
    int nState;                                 // 0x3C
};
#pragma pack(pop)

extern Entry_1405A1630** g_0000000141D23060;   // 0x0000000141D23060
extern unsigned long long g_0000000141D23068;  // 0x0000000141D23068

struct Slot_140149800
{
    int nFirst;
    int nCount;                                 // 0x04
    int aRest[2];
};

extern Slot_140149800 g_0000000141DEBC50[10];   // 0x0000000141DEBC50
extern int g_0000000141DEBD9C;   // 0x0000000141DEBD9C
extern void* g_0000000141DEBDA0;   // 0x0000000141DEBDA0

void StopEntry(Entry_1405A1630* pEntry);   // 0x00000001400EE210

inline Entry_1405A1630** FindEntry_140149800(Entry_1405A1630** pp, Entry_1405A1630** ppEnd, void* pKey)
{
    for (; pp != ppEnd; ++pp)
    {
        if ((*pp)->pKey == pKey)
            break;
    }
    return pp;
}

// Clears the ten slot counts; if a pending key is set and still listed, closes its entry; then clears the pending key.
// 0x0000000140149800
void sub_0000000140149800()
{
    for (int i = 0; i < 10; ++i)
        g_0000000141DEBC50[i].nCount = 0;
    if (g_0000000141DEBD9C && g_0000000141DEBDA0)
    {
        Entry_1405A1630** ppEnd = g_0000000141D23060 + g_0000000141D23068;
        Entry_1405A1630** ppFound = FindEntry_140149800(g_0000000141D23060, ppEnd, g_0000000141DEBDA0);
        if (ppFound != ppEnd)
            StopEntry(*ppFound);
    }
    g_0000000141DEBD9C = 0;
    g_0000000141DEBDA0 = nullptr;
}
