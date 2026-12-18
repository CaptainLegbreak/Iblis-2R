// A global's dynamic initializer, written as a plain function: 0x143561DC0 = 0x141207530(&flag), the flag starting false.

void* sub_0000000141207530(bool* pFlag);   // 0x0000000141207530
extern void* g_0000000143561DC0;   // 0x0000000143561DC0

// 0x0000000140053310
void sub_0000000140053310()
{
    bool bFlag = false;
    g_0000000143561DC0 = sub_0000000141207530(&bFlag);
}
