// A global's dynamic initializer, written as a plain function: 0x143561E08 = 0x1412072E0(&flag), the flag starting false.

void* sub_00000001412072E0(bool* pFlag);   // 0x00000001412072E0
extern void* g_0000000143561E08;   // 0x0000000143561E08

// 0x0000000140053350
void sub_0000000140053350()
{
    bool bFlag = false;
    g_0000000143561E08 = sub_00000001412072E0(&bFlag);
}
