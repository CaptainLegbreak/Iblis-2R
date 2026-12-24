int sub_0000000140B4BC10(const char* szFirst, const char* szSecond);   // 0x0000000140B4BC10
struct sub_0000000140C94720_Inner { char pad[0x18]; void* pKey; };
struct sub_0000000140C94720_Item { void* pVTable; sub_0000000140C94720_Inner* pInner; };

// 0x0000000140C94720
unsigned int sub_0000000140C94720(sub_0000000140C94720_Item* pFirst, sub_0000000140C94720_Item* pSecond)
{
    return (unsigned int)sub_0000000140B4BC10((const char*)pFirst->pInner->pKey, (const char*)pSecond->pInner->pKey) >> 31;
}
