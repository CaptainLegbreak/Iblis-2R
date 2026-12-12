struct D2Result1409B6220Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
    void* p10;                          // 0x10
    D2Result1409B6220Strc();
    D2Result1409B6220Strc(const D2Result1409B6220Strc&);
};

struct D2Object1409B6220Strc
{
    D2Result1409B6220Strc sub_0000000140800570(void* p1, void* p2, void* p3);   // 0x0000000140800570
    D2Result1409B6220Strc sub_00000001409B6220(void* p1, void* p2, void* p3);
};

// 0x00000001409B6220
D2Result1409B6220Strc D2Object1409B6220Strc::sub_00000001409B6220(void* p1, void* p2, void* p3)
{
    return sub_0000000140800570(p1, p2, p3);
}
