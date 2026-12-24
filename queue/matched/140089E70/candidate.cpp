struct sub_0000000140064930_Object
{
    virtual void Destroy(int nFlags);
};

struct sub_0000000140064930_Slot
{
    unsigned long long nTagged;             // 0x00
};

void sub_000000014005EF70(sub_0000000140064930_Slot* pSlot);   // 0x000000014005EF70

struct Element_0000000140089E70
{
    sub_0000000140064930_Slot tCallback;    // 0x00
    char aPadding[0x28 - 0x08];
};

struct Deque_0000000140089E70
{
    Element_0000000140089E70** ppMap;       // 0x00
    unsigned long long nMapSize;            // 0x08
    unsigned long long nOffset;             // 0x10
    unsigned long long nSize;               // 0x18
};

// 0x0000000140089E70
void sub_0000000140089E70(Deque_0000000140089E70* pThis)
{
    Element_0000000140089E70* pElement = &pThis->ppMap[(pThis->nOffset >> 3) & (pThis->nMapSize - 1)][pThis->nOffset & 7];
    sub_0000000140064930_Object* pObject;
    if (*(unsigned char*)&pElement->tCallback & 1)
        pObject = (sub_0000000140064930_Object*)(pElement->tCallback.nTagged & ~1ull);
    else
        pObject = (sub_0000000140064930_Object*)&pElement->tCallback;
    if (pObject)
    {
        pObject->Destroy(0);
        sub_000000014005EF70(&pElement->tCallback);
    }
    --pThis->nSize;
    ++pThis->nOffset;
}
