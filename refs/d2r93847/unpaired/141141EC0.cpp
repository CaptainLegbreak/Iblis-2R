struct sub_0000000141141EC0_Self
{
    char _unk0x00[0x10];
    void* pObject;                                   // +0x10
};

void sub_0000000141A661A0(void* pObject);   // 0x0000000141A661A0
void sub_0000000141A64A20(sub_0000000141141EC0_Self* pSelf);   // 0x0000000141A64A20

// 0x0000000141141EC0
void sub_0000000141141EC0(sub_0000000141141EC0_Self* pSelf)
{
    if (pSelf->pObject)
    {
        sub_0000000141A661A0(pSelf->pObject);
    }

    sub_0000000141A64A20(pSelf);
}
