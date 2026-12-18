unsigned long long sub_0000000141C03DD0(void* pObject, double fScale);   // 0x0000000141C03DD0

// 0x0000000141C03D80
unsigned long long sub_0000000141C03D80(void* pObject)
{
    unsigned long long nSize = sub_0000000141C03DD0(pObject, 1.0);
    return (nSize > 64 ? nSize : 64) * 2;
}
