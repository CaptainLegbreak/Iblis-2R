// Releases everything a renderer frame owns: the effect list, its own targets and the span of shared targets it uses.
struct Element_14092A140
{
    char pad0x00[0x88];
};

struct Array_14092A140
{
    Element_14092A140* pData;               // 0x00
    unsigned long long nCount;              // 0x08
};
void sub_000000014092A140(Array_14092A140* pArray, void* pList);   // 0x000000014092A140

struct Owner_14090DE10;
struct Target_14090D9E0
{
    char data[0xB0];

    void sub_000000014090D9E0(Owner_14090DE10* pOwner);   // 0x000000014090D9E0
};

extern Target_14090D9E0 g_0000000141D5FD80[];   // 0x0000000141D5FD80
// iblis: differs the same objects under the type names this unit uses

struct Settings_1408E5B00
{
    char unk0x000[0x348];
    char tBlock[1];                         // 0x348
};

struct Frame_1408E5B00
{
    Settings_1408E5B00* pSettings;          // 0x000
    char unk0x008[0x10];
    int nFirst;                             // 0x018
    int nEnd;                               // 0x01C
    char unk0x020[0x48];
    Target_14090D9E0 aPair[2];              // 0x068
    Target_14090D9E0 aTriple[3];            // 0x1C8
    Target_14090D9E0 tFirst;                // 0x3D8
    Target_14090D9E0 tSecond;               // 0x488
    Target_14090D9E0 tThird;                // 0x538
    char unk0x5E8[0x48];
    Array_14092A140 tEffects;               // 0x630
};

// 0x00000001408E5B00
void sub_00000001408E5B00(Frame_1408E5B00* pThis)
{
    sub_000000014092A140(&pThis->tEffects, pThis->pSettings->tBlock);
    for (Target_14090D9E0& tTarget : pThis->aTriple)
        tTarget.sub_000000014090D9E0((Owner_14090DE10*)pThis->pSettings->tBlock);
    for (int i = 0; i < 2; ++i)
        pThis->aPair[i].sub_000000014090D9E0((Owner_14090DE10*)pThis->pSettings->tBlock);
    pThis->tFirst.sub_000000014090D9E0((Owner_14090DE10*)pThis->pSettings->tBlock);
    pThis->tSecond.sub_000000014090D9E0((Owner_14090DE10*)pThis->pSettings->tBlock);
    pThis->tThird.sub_000000014090D9E0((Owner_14090DE10*)pThis->pSettings->tBlock);
    for (unsigned long long i = pThis->nFirst; i < (unsigned long long)pThis->nEnd; ++i)
        g_0000000141D5FD80[i].sub_000000014090D9E0((Owner_14090DE10*)pThis->pSettings->tBlock);
}
