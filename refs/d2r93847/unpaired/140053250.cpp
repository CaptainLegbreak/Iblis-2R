// A global's dynamic initializer, written as a plain function: 0x143561E00 = 0x141207680(&flag), the flag starting false.

void* sub_0000000141207680(bool* pFlag);   // 0x0000000141207680
extern void* g_0000000143561E00;   // 0x0000000143561E00

// 0x0000000140053250
void sub_0000000140053250()
{
    bool bFlag = false;
    g_0000000143561E00 = sub_0000000141207680(&bFlag);
}
