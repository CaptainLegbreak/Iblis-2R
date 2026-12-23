int sub_0000000140BC5FB0(const char* szFirst, const char* szSecond);   // 0x0000000140BC5FB0
struct sub_0000000140D17160_Inner { char pad[0x18]; void* pKey; };
struct sub_0000000140D17160_Item { void* pVTable; sub_0000000140D17160_Inner* pInner; };

// 0x0000000140D17160
unsigned int sub_0000000140D17160(sub_0000000140D17160_Item* pFirst, sub_0000000140D17160_Item* pSecond)
{
    return (unsigned int)sub_0000000140BC5FB0((const char*)pFirst->pInner->pKey, (const char*)pSecond->pInner->pKey) >> 31;
}
