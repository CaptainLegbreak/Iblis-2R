// Clears the output flag and returns 0 when the owner has its pointer at 0x6E8 set, else 3.
struct Owner_140B2B850
{
    char unk0x000[0x6E8];
    void* pValue;   // 0x6E8
};
struct Object_140B2B850
{
    char unk0x00[0x18];
    Owner_140B2B850* pOwner;   // 0x18
};

// 0x0000000140B2B850
int sub_0000000140B2B850(Object_140B2B850* pObject, bool* pOut)
{
    Owner_140B2B850* pOwner = pObject->pOwner;
    *pOut = false;
    return pOwner->pValue ? 0 : 3;
}
