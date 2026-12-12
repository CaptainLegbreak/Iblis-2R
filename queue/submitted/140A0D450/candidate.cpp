struct Object_140A0D450
{
    char _pad000[0x1A0];
    unsigned short nScale;          // 0x1A0
};

int sub_0000000140A0D300(Object_140A0D450* pObject);   // 0x0000000140A0D300

// 0x0000000140A0D450
long long sub_0000000140A0D450(Object_140A0D450* pObject)
{
    int nValue = sub_0000000140A0D300(pObject);
    long long nProduct = (long long)pObject->nScale * nValue;
    return (nProduct - (long long)((unsigned long long)nProduct >> 63) + 0x8000) >> 16;
}
