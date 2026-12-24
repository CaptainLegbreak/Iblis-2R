void sub_0000000140936E20(void* pThis);   // 0x0000000140936E20
struct Renderer_140936D50;
struct Binding_140936D50
{
    void Apply(Renderer_140936D50* pRenderer);   // 0x0000000140936D50
};

// 0x0000000140936D20
void sub_0000000140936D20(void* pThis, void* pArg)
{
    sub_0000000140936E20(pThis);
    ((Binding_140936D50*)pThis)->Apply((Renderer_140936D50*)pArg);
}
