struct sub_0000000140C41D10_Object
{
    char _unk0x00[0x70];
    void* pValue0x70;                                // +0x70
    void* pValue0x78;                                // +0x78
};

void sub_0000000140C412E0(sub_0000000140C41D10_Object* pObject);   // 0x0000000140C412E0

// 0x0000000140C41D10
void sub_0000000140C41D10(sub_0000000140C41D10_Object* pObject)
{
    sub_0000000140C412E0(pObject);
    pObject->pValue0x70 = nullptr;
    pObject->pValue0x78 = nullptr;
}
