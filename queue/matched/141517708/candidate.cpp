// The Debug build's source for this function (Iblis-2R-Debug 0x1435A0860) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

struct Object_1435A0860;
struct Object_1435A0860
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
};

extern char g_000000014151771C[];   // 0x000000014151771C

// 0x0000000141517708
void* sub_0000000141517708(Object_1435A0860* pArg1, void* pArg2)
{
    pArg1->p00 = g_000000014151771C;
    pArg1->p08 = pArg2;
    return pArg1;
}
