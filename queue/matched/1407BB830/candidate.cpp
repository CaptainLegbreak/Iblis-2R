// Checks a pending entry: with nothing pending returns 0; a missing entry or one in state 4 is finished off (returns 2), otherwise it is still busy (returns 1).
extern int g_0000000141C1C014;   // 0x0000000141C1C014
void sub_00000001407C2100();   // 0x00000001407C2100
struct Registry_1407C3170;
void sub_0000000140521200(Registry_1407C3170* pRegistry, unsigned int nEntity);   // 0x0000000140521200

struct Entry_1407BB830
{
    char unk0x00[0xC8];
    volatile unsigned char nState;          // 0xC8 (written by another thread)
};

// 0x00000001407BB830
int sub_00000001407BB830(void* pOwner, unsigned int nId, Entry_1407BB830** ppEntry, int bForce)
{
    if (!bForce && g_0000000141C1C014 <= 0)
        return 0;
    Entry_1407BB830* pEntry = *ppEntry;
    if (!pEntry)
    {
        sub_00000001407C2100();
        sub_0000000140521200((Registry_1407C3170*)pOwner, nId);
        --g_0000000141C1C014;
        return 2;
    }
    if (pEntry->nState == 4)
    {
        sub_00000001407C2100();
        --g_0000000141C1C014;
        return 2;
    }
    return 1;
}
