struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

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
            ((String_140035890*)pSlot)->assign("", 0);
        pThis->bSet = 0;
    }
    else
    {
        ((String_140035890*)(&pThis->aSlots[0]))->assign(pText->pData, pText->nLength);
        pThis->bSet = 1;
    }
}
