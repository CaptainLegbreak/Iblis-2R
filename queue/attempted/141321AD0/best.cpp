// 0x0000000141321AD0

struct Result_1413B1F60
{
    int pad00;                              // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
    int pad0C;                              // 0x0C
    int n10;                                // 0x10
    int pad14;                              // 0x14
    int pad18;                              // 0x18
    int pad1C;                              // 0x1C
};

Result_1413B1F60* sub_00000001413B1F60();   // 0x00000001413B1F60

// 0x0000000141321AD0
void sub_0000000141321AD0(int* p0, int* p1, int* p2, unsigned char* p3)
{
    Result_1413B1F60* pResult = sub_00000001413B1F60();
    *p3 = 2;
    *p0 = pResult->n04;
    *p1 = pResult->n08;
    *p2 = pResult->n10;
}
