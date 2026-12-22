// iblis: std:c++17
extern "C" long _InterlockedExchangeAdd(long volatile* pValue, long nAdd);
#pragma intrinsic(_InterlockedExchangeAdd)
struct SharedRef_0000000140532C30;
struct Shared_140144890;
struct _RTL_SRWLOCK;
struct sub_0000000140BC7BB0_Object;
long long sub_000000014052F810(long long, long long);   // 0x000000014052F810
char sub_00000001408E5DA0(long long);   // 0x00000001408E5DA0
void* sub_00000001408E57F0(void* *, long long, int);   // 0x00000001408E57F0
SharedRef_0000000140532C30* sub_0000000140532C30(SharedRef_0000000140532C30 *, SharedRef_0000000140532C30 *);   // 0x0000000140532C30
void sub_00000001408E62C0(Shared_140144890 *);   // 0x00000001408E62C0
extern _RTL_SRWLOCK g_0000000141E4EC48;   // 0x0000000141E4EC48
extern long long g_00000001415DCA10;   // 0x00000001415DCA10
extern sub_0000000140BC7BB0_Object g_0000000141E4EBB0;   // 0x0000000141E4EBB0
void sub_0000000140BC8180(void* , char *);   // 0x0000000140BC8180
extern long long g_00000001415DCA18;   // 0x00000001415DCA18

// Lifted from the image's own code with Ghidra's decompiler, its shape then found by search: names and types are inferred.
// 0x000000014052F750
long long* sub_000000014052F750(long long nArg1, long long *pArg2, long long nArg3)
{
    int *pValue1;
    int nValue1;
    char cValue1;
    long long nValue2;
    void* pValue2;
    void* pValue3;
    void* pValue4;

    *pArg2 = 0;
    if (nArg3 != 0)
    {
        nValue2 = sub_000000014052F810(nArg1, nArg3);
        if (nValue2 != 0)
        {
            cValue1 = sub_00000001408E5DA0(nValue2);
            if (cValue1 != 0)
            {
                pValue2 = sub_00000001408E57F0(&pValue3, nValue2, 0);
                sub_0000000140532C30((SharedRef_0000000140532C30 *)pArg2, (SharedRef_0000000140532C30 *)pValue2);
                pValue4 = pValue3;
                if (pValue4 != nullptr)
                {
                    pValue1 = (int *)((long long)pValue4 + 0x4688);
                    nValue1 = _InterlockedExchangeAdd((volatile long *)pValue1, -1);
                    if (nValue1 == 1)
                    {
                        sub_00000001408E62C0((Shared_140144890 *)pValue4);
                        ((void (*)(char *))g_00000001415DCA10)((char *)&g_0000000141E4EC48);
                        sub_0000000140BC8180((void* )((char *)&g_0000000141E4EBB0), (char *)pValue4);
                        ((void (*)(char *))g_00000001415DCA18)((char *)&g_0000000141E4EC48);
                    }
                }
            }
        }
        return pArg2;
    }
    return pArg2;
}
