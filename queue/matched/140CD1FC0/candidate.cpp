void* sub_0000000140CD2790(void* pThis, unsigned __int64* pTypeId);   // 0x0000000140CD2790
void* sub_0000000140D0FFB0(void* pThis, unsigned __int64* pTypeId);   // 0x0000000140D0FFB0
// iblis: differs 0x140CC4B00's autogen thunk declares it void(); it takes the forwarded (this, type id) pair, which both callers pass through untouched

// 0x0000000140CD1FC0
void* sub_0000000140CD1FC0(void* pThis, unsigned __int64* pTypeId)
{
    if (*pTypeId != 0x500DA77152B2393C)
        return sub_0000000140D0FFB0(pThis, pTypeId);
    return sub_0000000140CD2790(pThis, pTypeId);
}
