// 0x00000001405187D0
void* sub_00000001405187D0(unsigned long long* pValue)
{
    if (*(unsigned char*)pValue & 1)
        return (void*)(*pValue & ~1ull);
    return pValue;
}
