struct Unk140B24E30
{
    char unk0x00[0x08];
    void* pTarget;                          // 0x08
    char unk0x10[0x38 - 0x10];
    bool bMissing;                          // 0x38
    char unk0x39[0x40 - 0x39];
    char a40[1];                            // 0x40
};

bool sub_0000000140B2D9A0(void* pTarget, char* pKey);   // 0x0000000140B2D9A0

// 0x0000000140B24E30
void sub_0000000140B24E30(Unk140B24E30* pThis)
{
    if (pThis->pTarget)
        pThis->bMissing = !sub_0000000140B2D9A0(pThis->pTarget, pThis->a40);
}
