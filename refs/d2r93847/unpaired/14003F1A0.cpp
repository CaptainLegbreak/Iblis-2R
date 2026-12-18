// A global's dynamic initializer, written as a plain function: 0x142AAEC90 = 0x14110C850(&value), the value starting at 0.

void* sub_000000014110C850(int* pValue);   // 0x000000014110C850
extern void* g_0000000142AAEC90;   // 0x0000000142AAEC90

// 0x000000014003F1A0
void sub_000000014003F1A0()
{
    int nValue = 0;
    g_0000000142AAEC90 = sub_000000014110C850(&nValue);
}
