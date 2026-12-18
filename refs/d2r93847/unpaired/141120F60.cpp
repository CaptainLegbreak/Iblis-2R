// The member at +0x08 of the entry 0x141120EE0 finds, null when there is none.

struct sub_0000000141120EE0_Entry
{
    char _unk0x00[0x08];
    char tMember;                                    // +0x08
};

sub_0000000141120EE0_Entry* sub_0000000141120EE0(void* pObject);   // 0x0000000141120EE0

// 0x0000000141120F60
void* sub_0000000141120F60(void* pObject)
{
    if (sub_0000000141120EE0_Entry* pEntry = sub_0000000141120EE0(pObject))
    {
        return &pEntry->tMember;
    }
    return nullptr;
}
