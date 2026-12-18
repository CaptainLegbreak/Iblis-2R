struct sub_0000000140E37490_Self
{
    char _unk0x00[0x2E40];
    void* pObject;                                   // +0x2E40
    char _unk0x2E48[0xE908];
    int nState;                                      // +0x11750
};

void sub_0000000140ED8000(void* pObject);   // 0x0000000140ED8000

// 0x0000000140E37490
void sub_0000000140E37490(sub_0000000140E37490_Self* pSelf)
{
    sub_0000000140ED8000(pSelf->pObject);
    pSelf->nState = -1;
}
