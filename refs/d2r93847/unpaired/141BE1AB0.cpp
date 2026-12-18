struct sub_0000000141BE1AB0_Self
{
    void* pVTable;                                   // +0x00
    void* pObject;                                   // +0x08
};

void sub_0000000141BBB9A0(void* pObject);   // 0x0000000141BBB9A0
void sub_0000000141BE2320(sub_0000000141BE1AB0_Self* pSelf, void* pFirst, void* pSecond);   // 0x0000000141BE2320

// 0x0000000141BE1AB0
void sub_0000000141BE1AB0(sub_0000000141BE1AB0_Self* pSelf)
{
    sub_0000000141BBB9A0(pSelf->pObject);
    sub_0000000141BE2320(pSelf, nullptr, nullptr);
}
