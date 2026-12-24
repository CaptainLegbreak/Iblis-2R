// At exit: wipes and frees the global vector's storage, then clears its three pointers.
extern "C" void __stosb(unsigned char* pDest, unsigned char nValue, unsigned long long nCount);
#pragma intrinsic(__stosb)
void sub_00000001414E8158(void* pMemory);   // 0x00000001414E8158
// iblis: differs it frees the block passed in rcx (operator delete), which the units declaring it void() leave out

struct Vector_14154D250
{
    void** pFirst;   // 0x00
    void** pLast;    // 0x08
    void** pEnd;     // 0x10
};
extern Vector_14154D250 g_0000000142533140;   // 0x0000000142533140

// 0x000000014154D250
void sub_000000014154D250()
{
    void** pFirst = g_0000000142533140.pFirst;
    if (pFirst)
    {
        __stosb((unsigned char*)pFirst, 0, (g_0000000142533140.pEnd - pFirst) * sizeof(void*));
        sub_00000001414E8158(pFirst);
        g_0000000142533140.pLast = nullptr;
        g_0000000142533140.pEnd = nullptr;
        g_0000000142533140.pFirst = nullptr;
    }
}
