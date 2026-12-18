// A global's dynamic initializer, written as a plain function: 0x143561DE8 = 0x141207070(&flag), the flag starting false.

void* sub_0000000141207070(bool* pFlag);   // 0x0000000141207070
extern void* g_0000000143561DE8;   // 0x0000000143561DE8

// 0x00000001400532D0
void sub_00000001400532D0()
{
    bool bFlag = false;
    g_0000000143561DE8 = sub_0000000141207070(&bFlag);
}
