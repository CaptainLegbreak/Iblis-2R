struct sub_0000000140A42D60_Sink
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Add(void* pItem);
};

struct sub_0000000140A42D60_Object
{
    unsigned char aUnknown00[0x10];
    sub_0000000140A42D60_Sink* pSink;
};

struct sub_0000000140A42D60_Item
{
    void* pUnknown00;
    unsigned char aKey[8];
};

void* sub_0000000140A47F50(sub_0000000140A42D60_Object* pObject);   // 0x0000000140A47F50
void sub_0000000140A185A0(void* pTable, void* pKey);   // 0x0000000140A185A0

// 0x0000000140A42D60
void sub_0000000140A42D60(sub_0000000140A42D60_Object* pObject, sub_0000000140A42D60_Item* pItem)
{
    if (pItem == nullptr)
    {
        return;
    }
    sub_0000000140A185A0(sub_0000000140A47F50(pObject), pItem->aKey);
    pObject->pSink->Add(pItem);
}
