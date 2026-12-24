// 0x00000001404AA520
void* sub_00000001404AA520(unsigned long long* pValue)
{
    if (*(unsigned char*)pValue & 1)
        return (void*)(*pValue & ~1ull);
    return pValue;
}
