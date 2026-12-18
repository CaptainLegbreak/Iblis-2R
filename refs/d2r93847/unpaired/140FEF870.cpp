struct sub_0000000140FEF870_Object
{
    char _unk0x00[0x28];
    void* pValue0x28;                                // +0x28
    void* pValue0x30;                                // +0x30
};

void sub_0000000140FEF890(sub_0000000140FEF870_Object* pObject);   // 0x0000000140FEF890

// 0x0000000140FEF870
void sub_0000000140FEF870(sub_0000000140FEF870_Object* pObject)
{
    sub_0000000140FEF890(pObject);
    pObject->pValue0x28 = nullptr;
    pObject->pValue0x30 = nullptr;
}
