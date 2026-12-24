struct D2Result1409435D0Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
    void* p10;                          // 0x10
    D2Result1409435D0Strc();
    D2Result1409435D0Strc(const D2Result1409435D0Strc&);
};

struct D2Object1409435D0Strc
{
    D2Result1409435D0Strc sub_000000014078F450(void* p1, void* p2, void* p3);   // 0x000000014078F450
    D2Result1409435D0Strc sub_00000001409435D0(void* p1, void* p2, void* p3);
};

// 0x00000001409435D0
D2Result1409435D0Strc D2Object1409435D0Strc::sub_00000001409435D0(void* p1, void* p2, void* p3)
{
    return sub_000000014078F450(p1, p2, p3);
}
