void* sub_00000001412959D0(void* pObject);   // 0x00000001412959D0
void sub_00000001412957D0(void* pOwner, void* pObject);   // 0x00000001412957D0

// 0x0000000141295F90
void sub_0000000141295F90(void* pObject)
{
    void* pOwner = sub_00000001412959D0(pObject);
    sub_00000001412957D0(pOwner, pObject);
}
