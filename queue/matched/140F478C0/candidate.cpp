struct D2Object140F478C0Strc
{
    char pad0x00[0x60];
    void* p60;                          // 0x60
    void* p68;                          // 0x68
    char a70[8];                        // 0x70
};

void sub_0000000140F478E0(void* p1, void* p2, void* p3, void* p4);   // 0x0000000140F478E0

// 0x0000000140F478C0
void sub_0000000140F478C0(D2Object140F478C0Strc* pObject, void** ppValue)
{
    sub_0000000140F478E0(pObject->p60, pObject->a70, pObject->p68, *ppValue);
}
