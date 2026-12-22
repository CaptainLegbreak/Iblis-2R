#pragma pack(push, 4)
struct Entry_140610610
{
    int n00;                                    // 0x00
    int nRecord;                                // 0x04
    int n08;                                    // 0x08
    void* pKey;                                 // 0x0C
    char aUnk14[0x3c - 0x14];
    int nState;                                 // 0x3C
};
#pragma pack(pop)

extern Entry_140610610** g_0000000141E122A0;   // 0x0000000141E122A0
extern unsigned long long g_0000000141E122A8;  // 0x0000000141E122A8
void StopEntry(Entry_140610610* pEntry);   // 0x000000014010D5D0

extern int g_0000000141D70638;     // 0x0000000141D70638
extern int g_0000000141D7063C;     // 0x0000000141D7063C
extern int g_0000000141D70640;     // 0x0000000141D70640
extern int g_0000000141D70644;     // 0x0000000141D70644
extern void* g_0000000141D70648;   // 0x0000000141D70648
extern void* g_0000000141D70650;   // 0x0000000141D70650
extern int g_0000000141D70658;     // 0x0000000141D70658

// Stops the listed entry that has the key.
static __forceinline void StopByKey_1401B6440(void* pKey)
{
    Entry_140610610** pp = g_0000000141E122A0;
    Entry_140610610** ppEnd = pp + g_0000000141E122A8;
    for (; pp != ppEnd; ++pp)
    {
        Entry_140610610* pEntry = *pp;
        if (pEntry->pKey == pKey)
        {
            StopEntry(pEntry);
            break;
        }
    }
}

// Clears the state and stops the two entries it holds.
// 0x00000001401B6440
void sub_00000001401B6440()
{
    g_0000000141D70644 = 0;
    g_0000000141D70640 = 0;
    g_0000000141D7063C = 0;
    if (g_0000000141D70650)
    {
        StopByKey_1401B6440(g_0000000141D70650);
        g_0000000141D70650 = nullptr;
    }
    g_0000000141D70658 = 0;
    if (g_0000000141D70648)
    {
        StopByKey_1401B6440(g_0000000141D70648);
        g_0000000141D70648 = nullptr;
    }
    g_0000000141D70638 = 0;
}
