void sub_000000014091E5A0(void* pThis);   // 0x000000014091E5A0
struct Object_14091E690;
struct Context_14091E690;
void sub_000000014091E690(Object_14091E690* pThis, Context_14091E690* pContext);   // 0x000000014091E690

// 0x000000014091F840
void sub_000000014091F840(void* pThis, void* pArg)
{
    sub_000000014091E5A0(pThis);
    sub_000000014091E690((Object_14091E690*)pThis, (Context_14091E690*)pArg);
}
