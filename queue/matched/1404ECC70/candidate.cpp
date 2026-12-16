struct Object
{
    char pad000[0x57A];
    bool bClosing;                              // 0x57A
};

struct Owner_1404ECC70
{
    char pad000[0x38C];
    int nSelected;                              // 0x38C
    char pad390[0x3C8 - 0x390];
    Object* aPanels[3];                // 0x3C8
};

void sub_000000014067BB50(Object* pObject, unsigned char nMode);   // 0x000000014067BB50

// Walks the three panels from the last; a closing panel at the selected slot moves the selection down one, the
// others are refreshed (0x14067BB50) with whether they are the selected one. Stores the selection.
// 0x00000001404ECC70
void sub_00000001404ECC70(Owner_1404ECC70* pOwner, int nSelected)
{
    for (int nIndex = 2; nIndex >= 0; --nIndex)
    {
        Object* pPanel = pOwner->aPanels[nIndex];
        if (!pPanel)
            continue;

        if (pPanel->bClosing)
        {
            if (nIndex == nSelected)
            {
                int nPrevious = nSelected - 1;
                nSelected = nPrevious > 0 ? nPrevious : 0;
            }
        }
        else
        {
            sub_000000014067BB50(pPanel, nIndex == nSelected);
        }
    }
    pOwner->nSelected = nSelected;
}
