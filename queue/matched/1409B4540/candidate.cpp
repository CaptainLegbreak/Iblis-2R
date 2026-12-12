struct Unk1409B4540
{
    char unk0x00[0x110];
    int nMode;                              // 0x110
};

// 0x00000001409B4540
int sub_00000001409B4540(const Unk1409B4540* pThis)
{
    switch (pThis->nMode)
    {
    case 0:
        return 0x60;
    case 1:
        return 0x20;
    case 2:
        return 0x40;
    }
    return 0;
}
