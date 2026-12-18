struct sub_000000014107D440_Holder
{
    void* pOwner;                                    // +0x00
    void* pObject;                                   // +0x08
};

void sub_000000014107D470(void* pOwner, void* pObject);   // 0x000000014107D470

// 0x000000014107D440
void sub_000000014107D440(sub_000000014107D440_Holder* pHolder)
{
    if (pHolder->pObject)
    {
        sub_000000014107D470(pHolder->pOwner, pHolder->pObject);
        pHolder->pObject = nullptr;
    }
}
