struct sub_0000000140E5A200_Slot
{
    void* pData;                            // 0x00
    unsigned char aUnk08[0x50];
};

struct sub_0000000140E5A200_Entry
{
    void* pData;                            // 0x00
    unsigned char aUnk08[0x30];
};

struct sub_0000000140E5A200_Object
{
    unsigned char aUnk0000[0xCD0];
    sub_0000000140E5A200_Slot aSlots[8];        // 0x0CD0
    unsigned char aUnk0F90[0xCD8];
    sub_0000000140E5A200_Entry aEntries[8];     // 0x1C68
};

int sub_0000000140E59F00(void* pSlot, void* pEntry);   // 0x0000000140E59F00

// 0x0000000140E5A200
int sub_0000000140E5A200(sub_0000000140E5A200_Object* pThis)
{
    int nTotal = 0;
    for (int i = 0; i < 8; ++i)
        nTotal += sub_0000000140E59F00(pThis->aSlots[i].pData, pThis->aEntries[i].pData);
    return nTotal;
}
