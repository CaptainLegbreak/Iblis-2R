void sub_0000000140BCE050(const char* szText);   // 0x0000000140BCE050

struct sub_0000000140C78C80_Object
{
    char unk0x00[0x08];     // +0x00
    int nState;             // +0x08
    char unk0x0C[0x04];     // +0x0C
    void* pData;            // +0x10
};

// 0x0000000140C78C80
void sub_0000000140C78C80(sub_0000000140C78C80_Object* pObject, void* pData, void* pArg)
{
    pObject->nState = 1;
    sub_0000000140BCE050((const char*)pArg);
    pObject->pData = pData;
}
