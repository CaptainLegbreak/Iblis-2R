// The Debug build's source for this function (Iblis-2R-Debug 0x14350F3F0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_14350D320 {
static __forceinline void sub_000000014350D320(unsigned int optimization, unsigned char* bitspersample, int* hint)
{
    switch (optimization)
    {
    case 1:
    case 2:
        *bitspersample = 4;
        *hint = 6;
        return;
    case 3:
        *bitspersample = 6;
        *hint = 8;
        return;
    }
    *bitspersample = 5;
    *hint = 7;
}

}
static __forceinline void GetCompressionLevel(int a0, void* a1, void* a2) { dbg_14350D320::sub_000000014350D320(a0, (unsigned char*)a1, (int*)a2); }
void* sub_0000000140AAC4A0(void*, int, void*, int, int, unsigned char);   // 0x0000000140AAC4A0

// 0x0000000140AAD4A0
int sub_0000000140AAD4A0(void* dest, unsigned int* destsize, void* pArg3, int sourcesize, void* hint, int optimization)
{
    unsigned char bitspersample;
    GetCompressionLevel(optimization, &bitspersample, hint);
    unsigned int avail = *destsize;
    *destsize = (unsigned int)sub_0000000140AAC4A0(dest, avail, pArg3, sourcesize, 2, bitspersample);
    return *destsize <= avail ? 1 : 0;
}
