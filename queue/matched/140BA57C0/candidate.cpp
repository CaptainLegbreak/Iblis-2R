// Clears the output flag and returns 0 when the owner has its pointer at 0x6E8 set, else 3.
struct Owner_140BA57C0
{
    char unk0x000[0x6E8];
    void* pValue;   // 0x6E8
};
struct Object_140BA57C0
{
    char unk0x00[0x18];
    Owner_140BA57C0* pOwner;   // 0x18
};

// 0x0000000140BA57C0
int sub_0000000140BA57C0(Object_140BA57C0* pObject, bool* pOut)
{
    Owner_140BA57C0* pOwner = pObject->pOwner;
    *pOut = false;
    return pOwner->pValue ? 0 : 3;
}
