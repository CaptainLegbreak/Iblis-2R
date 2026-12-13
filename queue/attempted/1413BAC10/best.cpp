struct Item_1413BAC10
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
};
struct Object_1413BAC10
{
    void* pVTable;
    char* pText;
    long long nLength;
    char _unk0x18[0x18];
    int nFlags;
    char _unk0x34[0x4];
    Item_1413BAC10** pItems;
    int nItems;
};

// Clears every item, then empties the item list and the text.
// 0x00000001413BAC10
void sub_00000001413BAC10(Object_1413BAC10* pObject)
{
    for (int i = 0; i < pObject->nItems; ++i)
        pObject->pItems[i]->Clear();
    pObject->nItems = 0;
    pObject->nFlags = pObject->nItems;
    pObject->pText[0] = 0;
    pObject->nLength = 0;
}
