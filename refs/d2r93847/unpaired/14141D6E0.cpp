struct sub_000000014141D6E0_Object
{
    const void* pVTable;                             // +0x00
    void* pOwner;                                    // +0x08
};

void sub_00000001413388D0(sub_000000014141D6E0_Object* pObject);   // 0x00000001413388D0
extern const void* const g_0000000141FC84A0;   // 0x0000000141FC84A0

// Constructor written as a plain function.
// 0x000000014141D6E0
sub_000000014141D6E0_Object* sub_000000014141D6E0(sub_000000014141D6E0_Object* pObject, void* pOwner)
{
    pObject->pOwner = pOwner;
    pObject->pVTable = &g_0000000141FC84A0;
    sub_00000001413388D0(pObject);
    return pObject;
}
