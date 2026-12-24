struct Unk1408D9BA0Inner
{
    char unk0x00[0x08];
    void* p08;                              // 0x08
};

struct Unk1408D9BA0
{
    char unk0x00[0x08];
    Unk1408D9BA0Inner* p08;                    // 0x08
};

void sub_0000000140E79090(void* p, int nFlags);   // 0x0000000140E79090

// 0x00000001408D9BA0
bool sub_00000001408D9BA0(Unk1408D9BA0* pThis)
{
    sub_0000000140E79090(pThis->p08->p08, 0x10);
    return true;
}
