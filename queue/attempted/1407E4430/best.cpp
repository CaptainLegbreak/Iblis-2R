unsigned int sub_00000001407E73C0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407E73C0
struct String_1407E4C80
{
    char aHeader[16];
    union
    {
        struct
        {
            unsigned int nLength : 30;
            unsigned int nReserved : 1;
            unsigned int bExternal : 1;
        };
        int nFlags;
    };
    char aPadding[12];
    union { char* pExternal; char aStorage[16]; };
    char* Data() { char* p = aStorage; if (bExternal) p = pExternal; return p; }
};
struct Shared_0000000140614050;
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;
};
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0
bool sub_00000001407E5650(void* pFirst, void* pSecond);   // 0x00000001407E5650

struct Pair_1407E4430
{
    double a;
    double b;
};
struct Entry_1407E4430
{
    SharedRef_0000000140614050 tKey;    // 0x00
    Pair_1407E4430 t08;                 // 0x08
    double f18;                         // 0x18
    unsigned char bEmpty;               // 0x20
    char pad21[7];
};

struct Index_1407E4430
{
    int nIndex;
};

struct Table_1407E4430
{
    Entry_1407E4430* pSlots;            // 0x00
    unsigned int nCapacity;             // 0x08
    unsigned int nCount;                // 0x0C

    Index_1407E4430 Insert(const Entry_1407E4430& tEntry);
};

// 0x00000001407E4430
Index_1407E4430 Table_1407E4430::Insert(const Entry_1407E4430& tEntry)
{
    Shared_0000000140614050* pShared = tEntry.tKey.pShared;
    String_1407E4C80* pKey = reinterpret_cast<String_1407E4C80*>(pShared);
    const char* pText;
    unsigned int nLength;
    if (pKey)
    {
        nLength = pKey->nLength;
        pText = pKey->Data();
    }
    else
    {
        pText = 0;
        nLength = 0;
    }
    unsigned int nMask = nCapacity - 1;
    unsigned int nIndex = sub_00000001407E73C0(pText, nLength, nLength) & nMask;
    unsigned int nProbe = 0;
    while (!pSlots[nIndex].bEmpty)
    {
        if (pSlots[nIndex].bEmpty == tEntry.bEmpty && sub_00000001407E5650(&pSlots[nIndex], const_cast<Entry_1407E4430*>(&tEntry)))
        {
            Index_1407E4430 tIndex = { static_cast<int>(nIndex) };
            return tIndex;
        }
        ++nProbe;
        nIndex = (nIndex + nProbe) & nMask;
    }
    Entry_1407E4430* pSlot = &pSlots[nIndex];
    sub_000000014061D0E0(&pSlot->tKey, pShared);
    pSlot->t08 = tEntry.t08;
    pSlot->f18 = tEntry.f18;
    pSlot->bEmpty = tEntry.bEmpty;
    ++nCount;
    Index_1407E4430 tIndex = { static_cast<int>(nIndex) };
    return tIndex;
}

