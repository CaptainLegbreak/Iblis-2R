// At exit: wipes and frees the global vector's storage, then clears its three pointers.
extern "C" void __stosb(unsigned char* pDest, unsigned char nValue, unsigned long long nCount);
#pragma intrinsic(__stosb)
void sub_000000014157AA04(void* pMemory);   // 0x000000014157AA04
// iblis: differs it frees the block passed in rcx (operator delete), which the units declaring it void() leave out

struct Vector_1415DBAC0
{
    void** pFirst;   // 0x00
    void** pLast;    // 0x08
    void** pEnd;     // 0x10
};
extern Vector_1415DBAC0 g_0000000142622BA0;   // 0x0000000142622BA0

// 0x00000001415DBAC0
void sub_00000001415DBAC0()
{
    void** pFirst = g_0000000142622BA0.pFirst;
    if (pFirst)
    {
        __stosb((unsigned char*)pFirst, 0, (g_0000000142622BA0.pEnd - pFirst) * sizeof(void*));
        sub_000000014157AA04(pFirst);
        g_0000000142622BA0.pLast = nullptr;
        g_0000000142622BA0.pEnd = nullptr;
        g_0000000142622BA0.pFirst = nullptr;
    }
}
