// Removes the handle from its owner's index when the handle's page holds a live slot; returns 1 when removed.
struct Owner_1404C8280;

struct Index_1404C8280
{
    char unk0x00[0x08];
    unsigned int** pPagesBegin;   // 0x08
    unsigned int** pPagesEnd;     // 0x10
};

Index_1404C8280* Assure(Owner_1404C8280* pOwner);   // 0x00000001404CD870
void sub_00000001404CA3E0(Index_1404C8280* pIndex, Owner_1404C8280* pOwner, unsigned int nHandle);   // 0x00000001404CA3E0

// 0x00000001404C8280
int sub_00000001404C8280(Owner_1404C8280* pOwner, unsigned int nHandle)
{
    Index_1404C8280* pIndex = Assure(pOwner);
    const unsigned long long nPage = (nHandle >> 8) & 0xFFF;
    if (nPage < (unsigned long long)(pIndex->pPagesEnd - pIndex->pPagesBegin))
    {
        const unsigned int* pSlots = pIndex->pPagesBegin[nPage];
        if (pSlots && (pSlots[nHandle & 0xFF] & 0xFFFFF) != 0xFFFFF)
        {
            sub_00000001404CA3E0(pIndex, pOwner, nHandle);
            return 1;
        }
    }
    return 0;
}
