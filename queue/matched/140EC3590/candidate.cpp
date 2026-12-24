struct D2Object140EC3590Strc
{
    char pad0x00[0x60];
    void* p60;                          // 0x60
    void* p68;                          // 0x68
    char a70[8];                        // 0x70
};

void sub_0000000140EC35B0(void* p1, void* p2, void* p3, void* p4);   // 0x0000000140EC35B0

// 0x0000000140EC3590
void sub_0000000140EC3590(D2Object140EC3590Strc* pObject, void** ppValue)
{
    sub_0000000140EC35B0(pObject->p60, pObject->a70, pObject->p68, *ppValue);
}
