typedef void (*PFN_sub_00000001407F0970)(void*, void*, void*, void*);
extern PFN_sub_00000001407F0970 g_00000001415DC800;   // 0x00000001415DC800
// iblis: differs only used here through its pointer-argument ABI

// 0x00000001407F0970
void sub_00000001407F0970(void** p1, void* p2, void* p3, void* p4)
{
    g_00000001415DC800(*p1, p2, p3, p4);
}
