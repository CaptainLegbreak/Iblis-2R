// Removes the handle from its owner's index when the handle's page holds a live slot; returns 1 when removed.
struct Owner_140536B20;

struct Index_140536B20
{
    char unk0x00[0x08];
    unsigned int** pPagesBegin;   // 0x08
    unsigned int** pPagesEnd;     // 0x10
};

Index_140536B20* sub_000000014053C110(Owner_140536B20* pOwner);   // 0x000000014053C110
void sub_0000000140538C80(Index_140536B20* pIndex, Owner_140536B20* pOwner, unsigned int nHandle);   // 0x0000000140538C80

// 0x0000000140536B20
int sub_0000000140536B20(Owner_140536B20* pOwner, unsigned int nHandle)
{
    Index_140536B20* pIndex = sub_000000014053C110(pOwner);
    const unsigned long long nPage = (nHandle >> 8) & 0xFFF;
    if (nPage < (unsigned long long)(pIndex->pPagesEnd - pIndex->pPagesBegin))
    {
        const unsigned int* pSlots = pIndex->pPagesBegin[nPage];
        if (pSlots && (pSlots[nHandle & 0xFF] & 0xFFFFF) != 0xFFFFF)
        {
            sub_0000000140538C80(pIndex, pOwner, nHandle);
            return 1;
        }
    }
    return 0;
}
