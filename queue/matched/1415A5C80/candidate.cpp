typedef void (*PFN_sub_00000001415A5C80)(void*, void*, void*, void*);
extern PFN_sub_00000001415A5C80 g_00000001415DC580;   // 0x00000001415DC580
// iblis: differs only used here through its pointer-argument ABI

// 0x00000001415A5C80
void sub_00000001415A5C80(char* pThis, void* p2, void* p3, void* p4)
{
    g_00000001415DC580(pThis + 8, p2, p3, p4);
}
