// 0x0000000140B76590
unsigned __int64 sub_0000000140B76590(unsigned __int64* pKey, void* pUnused, unsigned __int64 nBuckets)
{
    return *pKey % nBuckets;
}
