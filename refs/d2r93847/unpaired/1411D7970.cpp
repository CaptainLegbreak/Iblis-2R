// Runs 0x1411D85E0 with 0, then returns the int the global pointer 0x142886808 points to.

void sub_00000001411D85E0(int nValue);   // 0x00000001411D85E0
extern int* g_0000000142886808;   // 0x0000000142886808

// 0x00000001411D7970
int sub_00000001411D7970()
{
    sub_00000001411D85E0(0);
    return *g_0000000142886808;
}
