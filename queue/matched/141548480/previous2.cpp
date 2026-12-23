typedef void (*PFN_sub_0000000141548480)(void*, void*, void*, void*);
extern long long g_00000001415DCA10;   // 0x00000001415DCA10
// iblis: differs only used here through its pointer-argument ABI

// 0x0000000141548480
void sub_0000000141548480(char* pThis, void* p2, void* p3, void* p4)
{
    (*(PFN_sub_0000000141548480*)&g_00000001415DCA10)(pThis + 8, p2, p3, p4);
}
