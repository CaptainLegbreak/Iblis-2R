struct D2Object14095A1D0Strc
{
    void* p0;                           // 0x00
    char a8[8];                         // 0x08
};

void sub_0000000140958AC0(void* p8, void* p2, void* p3, void* p4, void* p5, void* p6);   // 0x0000000140958AC0

// 0x000000014095A1D0
void sub_000000014095A1D0(D2Object14095A1D0Strc* pObject, void* p2, void* p3, void* p4, void* p5, void** pp6)
{
    void* pDropped;   // LTCG dropped this argument: the callee never reads it
    sub_0000000140958AC0(pObject->a8, p2, pDropped, p4, p5, *pp6);
}
