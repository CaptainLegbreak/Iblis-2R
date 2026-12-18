// A global's dynamic initializer, written as a plain function: 0x143561DF8 = 0x141207770(&flag), the flag starting false.

void* sub_0000000141207770(bool* pFlag);   // 0x0000000141207770
extern void* g_0000000143561DF8;   // 0x0000000143561DF8

// 0x0000000140053330
void sub_0000000140053330()
{
    bool bFlag = false;
    g_0000000143561DF8 = sub_0000000141207770(&bFlag);
}
