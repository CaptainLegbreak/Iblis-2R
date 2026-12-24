// At exit: wipes and frees the global vector's storage, then clears its three pointers.
extern "C" void __stosb(unsigned char* pDest, unsigned char nValue, unsigned long long nCount);
#pragma intrinsic(__stosb)
void sub_00000001414E8158(void* pMemory);   // 0x00000001414E8158
// iblis: differs it frees the block passed in rcx (operator delete), which the units declaring it void() leave out

struct Vector_14154D190
{
    void** pFirst;   // 0x00
    void** pLast;    // 0x08
    void** pEnd;     // 0x10
};
extern Vector_14154D190 g_0000000142533110;   // 0x0000000142533110

// 0x000000014154D190
void sub_000000014154D190()
{
    void** pFirst = g_0000000142533110.pFirst;
    if (pFirst)
    {
        __stosb((unsigned char*)pFirst, 0, (g_0000000142533110.pEnd - pFirst) * sizeof(void*));
        sub_00000001414E8158(pFirst);
        g_0000000142533110.pLast = nullptr;
        g_0000000142533110.pEnd = nullptr;
        g_0000000142533110.pFirst = nullptr;
    }
}
