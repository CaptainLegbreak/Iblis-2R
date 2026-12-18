// The member at +0x30 of the entry 0x14110C6B0 finds, null when there is none.

struct sub_000000014110C6B0_Entry
{
    char _unk0x00[0x30];
    char tMember;                                    // +0x30
};

sub_000000014110C6B0_Entry* sub_000000014110C6B0(void* pObject);   // 0x000000014110C6B0
// iblis: differs 0x14110C690 declares it as returning a slot pointer (void**)

// 0x000000014110C670
void* sub_000000014110C670(void* pObject)
{
    if (sub_000000014110C6B0_Entry* pEntry = sub_000000014110C6B0(pObject))
    {
        return &pEntry->tMember;
    }
    return nullptr;
}
