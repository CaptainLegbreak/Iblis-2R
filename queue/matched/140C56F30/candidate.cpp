void* sub_0000000140C57510(void* pThis, unsigned __int64* pTypeId);   // 0x0000000140C57510
void* sub_0000000140C8D5F0(void* pThis, unsigned __int64* pTypeId);   // 0x0000000140C8D5F0
// iblis: differs 0x140C49A10's autogen thunk declares it void(); it takes the forwarded (this, type id) pair, which both callers pass through untouched

// 0x0000000140C56F30
void* sub_0000000140C56F30(void* pThis, unsigned __int64* pTypeId)
{
    if (*pTypeId != 0x500DA77152B2393C)
        return sub_0000000140C8D5F0(pThis, pTypeId);
    return sub_0000000140C57510(pThis, pTypeId);
}
