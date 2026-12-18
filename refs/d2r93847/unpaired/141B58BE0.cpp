struct sub_0000000141B58BE0_Self
{
    char _unk0x00[0x18];
    void* pObject;                                   // +0x18
};

void sub_0000000141B5A140(void* pObject, void* pValue);   // 0x0000000141B5A140
void sub_0000000141B5A160(void* pObject, void* pValue);   // 0x0000000141B5A160

// 0x0000000141B58BE0
void sub_0000000141B58BE0(sub_0000000141B58BE0_Self* pSelf)
{
    sub_0000000141B5A140(pSelf->pObject, nullptr);
    sub_0000000141B5A160(pSelf->pObject, nullptr);
}
