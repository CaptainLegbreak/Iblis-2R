// A global's dynamic initializer, written as a plain function: 0x143561DF0 = 0x141206F80(&flag), the flag starting false.

void* sub_0000000141206F80(bool* pFlag);   // 0x0000000141206F80
extern void* g_0000000143561DF0;   // 0x0000000143561DF0

// 0x00000001400532F0
void sub_00000001400532F0()
{
    bool bFlag = false;
    g_0000000143561DF0 = sub_0000000141206F80(&bFlag);
}
