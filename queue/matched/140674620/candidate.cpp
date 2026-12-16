void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct Text_140674620
{
    const char* pData;
    unsigned long long nLength;
};

struct Slot_140674620
{
    char _unk[0x28];
};

struct Owner_140674620
{
    char _unk0[0x488];
    Slot_140674620 aSlots[4];
    int bSet;
};

// 0x0000000140674620
void sub_0000000140674620(Owner_140674620* pThis, const Text_140674620* pText)
{
    if (pText->nLength == 0)
    {
        Slot_140674620* pSlot = pThis->aSlots;
        for (int i = 4; i > 0; --i, ++pSlot)
            sub_0000000140069E00(pSlot, g_00000001415F6C40, 0);
        pThis->bSet = 0;
    }
    else
    {
        sub_0000000140069E00(&pThis->aSlots[0], pText->pData, pText->nLength);
        pThis->bSet = 1;
    }
}
