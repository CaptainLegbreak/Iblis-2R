// Runs 0x141BDDD60 on the global at 0x143BFD0B0, then 0x1412B0E58 on the global at 0x143BFD060 (a dynamic initializer or atexit
// destructor, written as a plain function).

void sub_0000000141BDDD60(void* pObject);   // 0x0000000141BDDD60
void sub_00000001412B0E58(void* pObject);   // 0x00000001412B0E58
extern char g_0000000143BFD0B0;   // 0x0000000143BFD0B0
extern char g_0000000143BFD060;   // 0x0000000143BFD060

// 0x0000000141CAF250
void sub_0000000141CAF250()
{
    sub_0000000141BDDD60(&g_0000000143BFD0B0);
    sub_00000001412B0E58(&g_0000000143BFD060);
}
