void sub_00000001409A9A60(void* pThis);   // 0x00000001409A9A60
struct Renderer_1409A9990;
struct Binding_1409A9990
{
    void Apply(Renderer_1409A9990* pRenderer);   // 0x00000001409A9990
};

// 0x00000001409A9960
void sub_00000001409A9960(void* pThis, void* pArg)
{
    sub_00000001409A9A60(pThis);
    ((Binding_1409A9990*)pThis)->Apply((Renderer_1409A9990*)pArg);
}
