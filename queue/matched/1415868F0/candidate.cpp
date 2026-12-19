typedef void (*PFN_sub_00000001415868F0)(void*, void*, void*, void*);
extern PFN_sub_00000001415868F0 g_00000001415DC898;   // 0x00000001415DC898
// iblis: differs only used here through its pointer-argument ABI

// 0x00000001415868F0
void sub_00000001415868F0(char* pThis, void* p2, void* p3, void* p4)
{
    g_00000001415DC898(pThis + 48, p2, p3, p4);
}
