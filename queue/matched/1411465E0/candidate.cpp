void sub_0000000140B760A0(void* pThis, bool bFlag);   // 0x0000000140B760A0
void* sub_0000000140B76810();   // 0x0000000140B76810

struct Unk1411465E0
{
    char unk0x00[0x88];
    void* p88;                              // 0x88
};

// 0x00000001411465E0
void sub_00000001411465E0(Unk1411465E0* pThis)
{
    sub_0000000140B760A0(pThis, true);
    pThis->p88 = sub_0000000140B76810();
}
