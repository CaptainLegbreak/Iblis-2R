struct Link_1400EE290;

#pragma pack(push, 1)
struct Unit_1400EE290
{
    char pad00[0x34];
    Link_1400EE290* pLink;   // 0x34
    int nState;              // 0x3C
    char pad40[0x12];
    int n52;                 // 0x52
};

struct Link_1400EE290
{
    void* p00;                  // 0x00
    char pad08[0xC];
    Unit_1400EE290* pUnit;      // 0x14
    char pad1C[0x34 - 0x1C];
};
#pragma pack(pop)

int sub_00000001405DE760(Link_1400EE290* pLink);   // 0x00000001405DE760
void sub_00000001405DC830(Link_1400EE290* pLink);   // 0x00000001405DC830

extern Link_1400EE290* g_00000001418FCA70;   // 0x00000001418FCA70
// iblis: differs this is the data pointer of that array, typed with the 0x34-byte links this loop walks
extern unsigned long long g_00000001418FCA78;   // 0x00000001418FCA78
extern int g_0000000141E073D8;   // 0x0000000141E073D8

void sub_00000001405DEA50(void* pUnused);   // 0x00000001405DEA50

struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140141A30();   // 0x0000000140141A30
struct Object_1407B30C0;
void sub_00000001407B30C0(Object_1407B30C0* pThis);   // 0x00000001407B30C0

// Closes every link of the global table, as 0x1400EE290 does for one unit: a live link records 0x1405DE760's
// result on its unit and is closed, then the unit is set to state 2 and both pointers are cleared. Runs only
// in state 5, and applies the setting from 0x140141A30 at the end.
// 0x000000014016F840
void sub_000000014016F840()
{
    if (g_0000000141E073D8 != 5)
        return;
    sub_00000001405DEA50(nullptr);
    for (unsigned long long i = 0; i < g_00000001418FCA78; ++i)
    {
        Link_1400EE290* pLink = &g_00000001418FCA70[i];
        if (pLink->p00)
        {
            if (pLink->pUnit)
                pLink->pUnit->n52 = sub_00000001405DE760(pLink);
            sub_00000001405DC830(pLink);
        }
        if (pLink->pUnit)
        {
            pLink->pUnit->nState = 2;
            pLink->pUnit->pLink = 0;
            pLink->pUnit = 0;
        }
    }
    sub_00000001407B30C0((Object_1407B30C0*)sub_0000000140141A30());
}
