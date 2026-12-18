struct sub_0000000140C9B8B0_Object
{
    char _unk0x00[0x40];
    void* pFirst;                                    // +0x40
    void* pSecond;                                   // +0x48
    int nCount;                                      // +0x50
};

void sub_0000000140C8CC40(sub_0000000140C9B8B0_Object* pObject);   // 0x0000000140C8CC40

// 0x0000000140C9B8B0
sub_0000000140C9B8B0_Object* sub_0000000140C9B8B0(sub_0000000140C9B8B0_Object* pObject)
{
    sub_0000000140C8CC40(pObject);
    pObject->pFirst = nullptr;
    pObject->pSecond = nullptr;
    pObject->nCount = 0;
    return pObject;
}
