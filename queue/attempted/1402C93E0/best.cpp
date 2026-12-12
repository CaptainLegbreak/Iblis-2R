struct Slots_1402C93E0
{
    char pad0[0x28];
    unsigned short aSlots[4];   // 0x28
    char pad30[0x70 - 0x30];
    unsigned char nActive;  // 0x70
};

void sub_00000001402C8FD0(Slots_1402C93E0* pSlots, unsigned char nIndex);   // 0x00000001402C8FD0

// 0x00000001402C93E0
void sub_00000001402C93E0(void* pContext, Slots_1402C93E0* pSlots)
{
    unsigned char nActive = pSlots->nActive;
    if (nActive < 4 && pSlots->aSlots[nActive])
        return;
    unsigned char nIndex = 0;
    for (; nIndex < 4; ++nIndex)
    {
        if (pSlots->aSlots[nIndex])
            break;
    }
    sub_00000001402C8FD0(pSlots, nIndex);
    pSlots->nActive = nIndex;
}
