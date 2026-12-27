// The Debug build's source for this function (Iblis-2R-Debug 0x1457E4130) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstdlib>
#include <cstring>
// 0x0000000141478AD0
void sub_0000000141478AD0(void* pArg1, void* pArg2, int nArg3)
{
    if (pArg1 != pArg2)
    {
        free(pArg1);   // 0x00000001414E8158
        return;
    }

}
