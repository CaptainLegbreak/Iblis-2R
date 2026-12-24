// Forwards to sub_000000014145E260 with true as the second argument.
void sub_000000014145E260(void* pObject, bool bFlag, int nValue);   // 0x000000014145E260

// 0x000000014145E250
void sub_000000014145E250(void* pObject, int nValue)
{
    return sub_000000014145E260(pObject, true, nValue);
}
