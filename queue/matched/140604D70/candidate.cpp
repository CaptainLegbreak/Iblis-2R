struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

struct Text_140604D70
{
    const char* pData;
    unsigned long long nLength;
};

struct Slot_140604D70
{
    char _unk[0x28];
};

struct Owner_140604D70
{
    char _unk0[0x488];
    Slot_140604D70 aSlots[4];
    int bSet;
};

// 0x0000000140604D70
void sub_0000000140604D70(Owner_140604D70* pThis, const Text_140604D70* pText)
{
    if (pText->nLength == 0)
    {
        Slot_140604D70* pSlot = pThis->aSlots;
        for (int i = 4; i > 0; --i, ++pSlot)
            ((String_1400357E0*)pSlot)->assign("", 0);
        pThis->bSet = 0;
    }
    else
    {
        ((String_1400357E0*)(&pThis->aSlots[0]))->assign(pText->pData, pText->nLength);
        pThis->bSet = 1;
    }
}
