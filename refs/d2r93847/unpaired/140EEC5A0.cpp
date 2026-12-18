struct sub_0000000140EEC5A0_Object
{
    void* pHandle;                                   // +0x00
    char _unk0x08[0x1C];
    int nValue;                                      // +0x24
};

void sub_0000000140F6B160(void* pHandle);   // 0x0000000140F6B160

// 0x0000000140EEC5A0
void sub_0000000140EEC5A0(sub_0000000140EEC5A0_Object* pObject)
{
    sub_0000000140F6B160(pObject->pHandle);
    pObject->nValue = 0;
}
