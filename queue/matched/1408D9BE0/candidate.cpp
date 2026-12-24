struct Unk1408D9BE0Inner
{
    char unk0x00[0x08];
    void* p08;                              // 0x08
};

struct Unk1408D9BE0
{
    char unk0x00[0x08];
    Unk1408D9BE0Inner* p08;                    // 0x08
};

void sub_0000000140E79090(void* p, int nFlags);   // 0x0000000140E79090

// 0x00000001408D9BE0
bool sub_00000001408D9BE0(Unk1408D9BE0* pThis)
{
    sub_0000000140E79090(pThis->p08->p08, 1);
    return true;
}
