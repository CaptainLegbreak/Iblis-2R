struct sub_0000000140069E80_Object
{
    virtual void Destroy(int nFlags);
};

struct sub_0000000140069E80_Slot
{
    unsigned long long nTagged;             // 0x00
};

void sub_000000014005F1C0(sub_0000000140069E80_Slot* pSlot);   // 0x000000014005F1C0

struct Element_000000014009A570
{
    sub_0000000140069E80_Slot tCallback;    // 0x00
    char aPadding[0x28 - 0x08];
};

struct Deque_000000014009A570
{
    Element_000000014009A570** ppMap;       // 0x00
    unsigned long long nMapSize;            // 0x08
    unsigned long long nOffset;             // 0x10
    unsigned long long nSize;               // 0x18
};

// 0x000000014009A570
void sub_000000014009A570(Deque_000000014009A570* pThis)
{
    Element_000000014009A570* pElement = &pThis->ppMap[(pThis->nOffset >> 3) & (pThis->nMapSize - 1)][pThis->nOffset & 7];
    sub_0000000140069E80_Object* pObject;
    if (*(unsigned char*)&pElement->tCallback & 1)
        pObject = (sub_0000000140069E80_Object*)(pElement->tCallback.nTagged & ~1ull);
    else
        pObject = (sub_0000000140069E80_Object*)&pElement->tCallback;
    if (pObject)
    {
        pObject->Destroy(0);
        sub_000000014005F1C0(&pElement->tCallback);
    }
    --pThis->nSize;
    ++pThis->nOffset;
}
