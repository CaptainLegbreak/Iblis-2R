// A global's dynamic initializer, written as a plain function: 0x143561DB8 = 0x141207890(&flag), the flag starting false.

void* sub_0000000141207890(bool* pFlag);   // 0x0000000141207890
extern void* g_0000000143561DB8;   // 0x0000000143561DB8

// 0x00000001400532B0
void sub_00000001400532B0()
{
    bool bFlag = false;
    g_0000000143561DB8 = sub_0000000141207890(&bFlag);
}
