// A global's dynamic initializer, written as a plain function: 0x143561DD0 = 0x141207160(&flag), the flag starting false.

void* sub_0000000141207160(bool* pFlag);   // 0x0000000141207160
extern void* g_0000000143561DD0;   // 0x0000000143561DD0

// 0x0000000140053270
void sub_0000000140053270()
{
    bool bFlag = false;
    g_0000000143561DD0 = sub_0000000141207160(&bFlag);
}
