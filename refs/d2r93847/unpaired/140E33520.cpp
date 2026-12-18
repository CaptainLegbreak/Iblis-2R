struct sub_0000000140E33520_Self
{
    char _unk0x00[0x2E40];
    void* pObject;                                   // +0x2E40
    char _unk0x2E48[0xE908];
    int nState;                                      // +0x11750
};

void sub_0000000140ED7DD0(void* pObject);   // 0x0000000140ED7DD0

// 0x0000000140E33520
void sub_0000000140E33520(sub_0000000140E33520_Self* pSelf)
{
    sub_0000000140ED7DD0(pSelf->pObject);
    pSelf->nState = 1;
}
