int sub_00000001411D85E0(int nValue);   // 0x00000001411D85E0
// iblis: differs its result is tested here
extern int* g_0000000142886808;   // 0x0000000142886808

typedef int (*sub_00000001411D6F00_Func)();

// 0x00000001411D6F00
int sub_00000001411D6F00()
{
    if (sub_00000001411D85E0(0))
    {
        return 1;
    }

    return ((sub_00000001411D6F00_Func*)g_0000000142886808)[4]();
}
