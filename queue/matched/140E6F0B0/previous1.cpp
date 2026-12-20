extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned __int64 nSize);
#pragma intrinsic(memset)

// 0x0000000140E6F0B0
void sub_0000000140E6F0B0(unsigned char* pDest, __int64 nStride)
{
    for (int y = 0; y < 32; y++)
    {
        memset(pDest, 0x80, 32);
        pDest += nStride;
    }
}
