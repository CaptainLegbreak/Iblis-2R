// Sets two flags (both on) on the block at +0x50B5F0 of the object sub_0000000140B8B7B0 returns.
struct Flags140BDDF60
{
    bool bFirst;
    bool bSecond;
};

char* sub_0000000140B8B7B0(void* pContext);   // 0x0000000140B8B7B0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_0000000140BADC00(void* pBlock, const Flags140BDDF60* pFlags);   // 0x0000000140BADC00
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x0000000140BDDF60
void sub_0000000140BDDF60(void* pContext)
{
    char* pObject = sub_0000000140B8B7B0(pContext);
    Flags140BDDF60 flags;
    flags.bFirst = true;
    flags.bSecond = true;
    sub_0000000140BADC00(pObject + 0x50b5f0, &flags);
}
