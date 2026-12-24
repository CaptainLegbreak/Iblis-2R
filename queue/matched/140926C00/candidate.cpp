// True when both flags at +0x108/+0x109 are set, or both pointers at +0xD8/+0xE0 are present.
struct Obj140926C00
{
    char unk0x000[0xd8];
    void* pFirst;       // +0xD8
    void* pSecond;      // +0xE0
    char unk0x0E8[0x20];
    bool bFirst;        // +0x108
    bool bSecond;       // +0x109
};

// 0x0000000140926C00
bool sub_0000000140926C00(const Obj140926C00* pThis)
{
    if (pThis->bFirst && pThis->bSecond)
        return true;
    return pThis->pSecond && pThis->pFirst;
}
