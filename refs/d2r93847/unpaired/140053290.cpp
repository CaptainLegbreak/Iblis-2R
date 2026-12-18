// A global's dynamic initializer, written as a plain function: 0x143561DC8 = 0x141206EB0(&flag), the flag starting false.

void* sub_0000000141206EB0(bool* pFlag);   // 0x0000000141206EB0
extern void* g_0000000143561DC8;   // 0x0000000143561DC8

// 0x0000000140053290
void sub_0000000140053290()
{
    bool bFlag = false;
    g_0000000143561DC8 = sub_0000000141206EB0(&bFlag);
}
