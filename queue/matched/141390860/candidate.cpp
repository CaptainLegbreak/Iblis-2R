// Forwarding overload: the eighth argument becomes the first, the fourth is dropped.
void* sub_00000001413903D0(void* a8, void* a2, void* a3, void* a5, void* a6, void* a7); // 0x00000001413903D0

// 0x0000000141390860
void* sub_0000000141390860(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7, void* a8)
{
    return sub_00000001413903D0(a8, a2, a3, a5, a6, a7);
}
