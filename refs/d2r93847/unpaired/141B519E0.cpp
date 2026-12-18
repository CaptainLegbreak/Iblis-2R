// Stores 0x14122C280 of the performance counter in *pResult and returns it.

long long sub_0000000140A575F0();   // 0x0000000140A575F0
unsigned long long sub_000000014122C280(long long nCounter);   // 0x000000014122C280

// 0x0000000141B519E0
unsigned long long* sub_0000000141B519E0(void* pUnused, unsigned long long* pResult)
{
    *pResult = sub_000000014122C280(sub_0000000140A575F0());
    return pResult;
}
