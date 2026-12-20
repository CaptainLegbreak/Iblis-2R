typedef void (*PFN_sub_00000001407CA900)(void*, void*, void*, void*);
extern PFN_sub_00000001407CA900 DeleteCriticalSection;   // 0x00000001415DCA58
// iblis: differs only used here through its pointer-argument ABI

// 0x00000001407CA900
void sub_00000001407CA900(char* pThis, void* p2, void* p3, void* p4)
{
    DeleteCriticalSection(pThis + 16, p2, p3, p4);
}
