// Sets two flags (both on) on the block at +0x50B5F0 of the object sub_0000000140C062C0 returns.
struct Flags140C59360
{
    bool bFirst;
    bool bSecond;
};

char* sub_0000000140C062C0(void* pContext);   // 0x0000000140C062C0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_0000000140C28AF0(void* pBlock, const Flags140C59360* pFlags);   // 0x0000000140C28AF0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x0000000140C59360
void sub_0000000140C59360(void* pContext)
{
    char* pObject = sub_0000000140C062C0(pContext);
    Flags140C59360 flags;
    flags.bFirst = true;
    flags.bSecond = true;
    sub_0000000140C28AF0(pObject + 0x50b5f0, &flags);
}
