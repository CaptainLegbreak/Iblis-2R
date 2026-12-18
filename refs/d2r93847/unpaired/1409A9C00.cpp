struct sub_00000001409A9C00_Holder
{
    void* pObject;                                   // +0x00
    char _unk0x08[0x18];
    bool bOwned;                                     // +0x20
};

void sub_0000000140972CD0(void* pObject);   // 0x0000000140972CD0

// 0x00000001409A9C00
void sub_00000001409A9C00(sub_00000001409A9C00_Holder* pHolder)
{
    if (pHolder->bOwned)
    {
        sub_0000000140972CD0(pHolder->pObject);
        pHolder->pObject = nullptr;
    }
}
