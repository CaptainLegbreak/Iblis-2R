struct D2Object140405E10Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
    void* p10;                          // 0x10
};

void sub_0000000140404C70(void* a1, void* a2, void* a3);   // 0x0000000140404C70

// 0x0000000140405E10
void sub_0000000140405E10(D2Object140405E10Strc* pObject, void** ppValue)
{
    sub_0000000140404C70(pObject->p8, pObject->p10, *ppValue);
}
