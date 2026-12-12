struct Extra_1410138E0
{
    Extra_1410138E0() : p0(nullptr), p8(nullptr) {}
    void* p0;   // 0x00
    void* p8;   // 0x08
};

void sub_0000000141016200(void* p1, void* p2, void* p3, void* p4, Extra_1410138E0* pExtra, void* p5, int n6, void* p7);   // 0x0000000141016200

// 0x00000001410138E0
void sub_00000001410138E0(void* p1, void* p2, void* p3, void* p4, void* p5, int n6, void* p7)
{
    Extra_1410138E0 tExtra;
    sub_0000000141016200(p1, p2, p3, p4, &tExtra, p5, n6, p7);
}
