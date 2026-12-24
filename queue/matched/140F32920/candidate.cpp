struct D2Local_140F32920
{
    char unk0x00[0x14];
    unsigned short nFlags;                  // 0x14
};

struct Object_140F32860 {
    static void Update(D2Local_140F32920* pThis); // 0x0000000140F32860
};
// Object_140F32860::Update declaration moved to stub struct above

// 0x0000000140F32920
bool sub_0000000140F32920(D2Local_140F32920* pThis)
{
    pThis->nFlags &= ~8;
    Object_140F32860::Update(pThis);
    return true;
}
