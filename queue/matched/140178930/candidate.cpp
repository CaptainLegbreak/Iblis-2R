#pragma pack(push, 4)
struct Entry_140610610
{
    char pad00[0x0C];
    void* pKey;                                 // 0x0C
    char aUnk14[0x3c - 0x14];
    int nState;                                 // 0x3C
};
#pragma pack(pop)

extern Entry_140610610** g_0000000141E122A0;   // 0x0000000141E122A0
extern unsigned long long g_0000000141E122A8;  // 0x0000000141E122A8

struct Slot_140178930
{
    int nFirst;
    int nCount;                                 // 0x04
    int aRest[2];
};

extern Slot_140178930 g_0000000141EDAEC0[10];   // 0x0000000141EDAEC0
extern int g_0000000141EDB00C;   // 0x0000000141EDB00C
extern void* g_0000000141EDB010;   // 0x0000000141EDB010

void StopEntry(Entry_140610610* pEntry);   // 0x000000014010D5D0

inline Entry_140610610** FindEntry_140178930(Entry_140610610** pp, Entry_140610610** ppEnd, void* pKey)
{
    for (; pp != ppEnd; ++pp)
    {
        if ((*pp)->pKey == pKey)
            break;
    }
    return pp;
}

// Clears the ten slot counts; if a pending key is set and still listed, closes its entry; then clears the pending key.
// 0x0000000140178930
void sub_0000000140178930()
{
    for (int i = 0; i < 10; ++i)
        g_0000000141EDAEC0[i].nCount = 0;
    if (g_0000000141EDB00C && g_0000000141EDB010)
    {
        Entry_140610610** ppEnd = g_0000000141E122A0 + g_0000000141E122A8;
        Entry_140610610** ppFound = FindEntry_140178930(g_0000000141E122A0, ppEnd, g_0000000141EDB010);
        if (ppFound != ppEnd)
            StopEntry(*ppFound);
    }
    g_0000000141EDB00C = 0;
    g_0000000141EDB010 = nullptr;
}
