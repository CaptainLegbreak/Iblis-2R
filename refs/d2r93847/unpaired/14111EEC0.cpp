// True when 0x141120870 succeeds (a non-negative HRESULT) on the object behind +0x1C8.

struct sub_000000014111EEC0_Owner
{
    char _unk0x00[0x1C8];
    void** ppObject;                                 // +0x1C8
};

long sub_0000000141120870(void* pObject);   // 0x0000000141120870

// 0x000000014111EEC0
bool sub_000000014111EEC0(sub_000000014111EEC0_Owner* pOwner)
{
    return sub_0000000141120870(*pOwner->ppObject) >= 0;
}
