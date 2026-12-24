struct Unk1408BDED0
{
    char unk0x00[0x58];
    unsigned int n58;                       // 0x58
    int n5C;                                // 0x5C
    char unk0x60[0x64 - 0x60];
    int n64;                                // 0x64
};

// 0x00000001408BDED0
bool sub_00000001408BDED0(void* pThis, const Unk1408BDED0* pInfo)
{
    return pInfo->n58 <= 2 && pInfo->n64 == 4 && pInfo->n5C != 6 && pInfo->n5C != 7;
}
