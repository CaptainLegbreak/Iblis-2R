// iblis: std:c++17
extern "C" long _InterlockedExchangeAdd(long volatile* pValue, long nAdd);
#pragma intrinsic(_InterlockedExchangeAdd)
struct SharedRef_00000001404C4390;
struct Shared_14011F490;
struct _RTL_SRWLOCK;
struct sub_0000000140B4D810_Object;
long long sub_00000001404C0F70(long long, long long);   // 0x00000001404C0F70
char sub_0000000140874970(long long);   // 0x0000000140874970
void* sub_00000001408743C0(void* *, long long, int);   // 0x00000001408743C0
SharedRef_00000001404C4390* sub_00000001404C4390(SharedRef_00000001404C4390 *, SharedRef_00000001404C4390 *);   // 0x00000001404C4390
void sub_0000000140874E90(Shared_14011F490 *);   // 0x0000000140874E90
extern _RTL_SRWLOCK g_0000000141D5F998;   // 0x0000000141D5F998
extern long long g_000000014154E9F8;   // 0x000000014154E9F8
extern sub_0000000140B4D810_Object g_0000000141D5F900;   // 0x0000000141D5F900
void sub_0000000140B4DDE0(void* , char *);   // 0x0000000140B4DDE0
extern long long g_000000014154EA00;   // 0x000000014154EA00

// Lifted from the image's own code with Ghidra's decompiler, its shape then found by search: names and types are inferred.
// 0x00000001404C0EB0
long long* sub_00000001404C0EB0(long long nArg1, long long *pArg2, long long nArg3)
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
        nValue2 = sub_00000001404C0F70(nArg1, nArg3);
        if (nValue2 != 0)
        {
            cValue1 = sub_0000000140874970(nValue2);
            if (cValue1 != 0)
            {
                pValue2 = sub_00000001408743C0(&pValue3, nValue2, 0);
                sub_00000001404C4390((SharedRef_00000001404C4390 *)pArg2, (SharedRef_00000001404C4390 *)pValue2);
                pValue4 = pValue3;
                if (pValue4 != nullptr)
                {
                    pValue1 = (int *)((long long)pValue4 + 0x4688);
                    nValue1 = _InterlockedExchangeAdd((volatile long *)pValue1, -1);
                    if (nValue1 == 1)
                    {
                        sub_0000000140874E90((Shared_14011F490 *)pValue4);
                        ((void (*)(char *))g_000000014154E9F8)((char *)&g_0000000141D5F998);
                        sub_0000000140B4DDE0((void* )((char *)&g_0000000141D5F900), (char *)pValue4);
                        ((void (*)(char *))g_000000014154EA00)((char *)&g_0000000141D5F998);
                    }
                }
            }
        }
        return pArg2;
    }
    return pArg2;
}
