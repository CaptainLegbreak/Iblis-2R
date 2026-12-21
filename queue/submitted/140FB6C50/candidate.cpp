struct D2Local_140FB6C50
{
    char unk0x00[0x14];
    unsigned short nFlags;                  // 0x14
};

struct Object_140FB6B90 {
    static void Update(D2Local_140FB6C50* pThis); // 0x0000000140FB6B90
};
// Object_140FB6B90::Update declaration moved to stub struct above

// 0x0000000140FB6C50
bool sub_0000000140FB6C50(D2Local_140FB6C50* pThis)
{
    pThis->nFlags &= ~8;
    Object_140FB6B90::Update(pThis);
    return true;
}
