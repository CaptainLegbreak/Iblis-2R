// Sets the flag g_0000000141ED497D; when clearing it, closes the current entry g_0000000141ED9F40 through
// 0x14010FAC0 if it is listed in g_0000000141E122A0 with state 1.
#pragma pack(push, 4)
struct Entry_140610610
{
    char pad00[0x0C];
    void* pKey;                                 // 0x0C
    char aUnk14[0x3c - 0x14];
    int nState;                                 // 0x3C
};
#pragma pack(pop)

extern void* g_0000000141ED9F40;   // 0x0000000141ED9F40
extern Entry_140610610** g_0000000141E122A0;   // 0x0000000141E122A0
extern unsigned long long g_0000000141E122A8;  // 0x0000000141E122A8
extern bool g_0000000141ED497D;   // 0x0000000141ED497D
void sub_000000014010FAC0(void* pOwner, int nArg1, int nArg2, int nReason);   // 0x000000014010FAC0
// The third argument is never set at any call site (LTCG dropped it, build/ltcg_dropped_args.json); its value here is a placeholder.

// 0x000000014014C8E0
void sub_000000014014C8E0(bool bValue)
{
    if (!bValue && g_0000000141ED9F40)
    {
        Entry_140610610** ppEnd = g_0000000141E122A0 + g_0000000141E122A8;
        for (Entry_140610610** pp = g_0000000141E122A0; pp != ppEnd; ++pp)
        {
            if ((*pp)->pKey == g_0000000141ED9F40)
            {
                if ((*pp)->nState == 1)
                {
                    sub_000000014010FAC0(g_0000000141ED9F40, 0, 0, 0x19);
                    g_0000000141ED9F40 = nullptr;
                }
                break;
            }
        }
    }
    g_0000000141ED497D = bValue;
}
