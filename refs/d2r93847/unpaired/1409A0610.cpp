struct sub_00000001409A0610_Holder
{
    void* pObject;                                   // +0x00
    void* pFirst;                                    // +0x08
    void* pSecond;                                   // +0x10
    void* pThird;                                    // +0x18
};

void sub_0000000140972CD0(void* pObject);   // 0x0000000140972CD0

// 0x00000001409A0610
void sub_00000001409A0610(sub_00000001409A0610_Holder* pHolder)
{
    sub_0000000140972CD0(pHolder->pObject);
    pHolder->pObject = nullptr;
    pHolder->pFirst = nullptr;
    pHolder->pSecond = nullptr;
    pHolder->pThird = nullptr;
}
