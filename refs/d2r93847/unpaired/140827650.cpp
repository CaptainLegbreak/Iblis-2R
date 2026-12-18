struct sub_0000000140827650_Object
{
    char _unk0x00[0x48];
    void* pSource;                                   // +0x48
};

unsigned short sub_0000000140998A10(void* pSource);   // 0x0000000140998A10
void sub_000000014098D9C0(unsigned short nId, void* pArg);   // 0x000000014098D9C0

// 0x0000000140827650
void sub_0000000140827650(sub_0000000140827650_Object* pObject, void* pArg)
{
    const unsigned short nId = sub_0000000140998A10(pObject->pSource);
    sub_000000014098D9C0(nId, pArg);
}
