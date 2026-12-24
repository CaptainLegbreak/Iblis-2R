// Forwards the member at +0x08 and the referenced value to sub_00000001412C0B70.

struct sub_00000001412C4610_Object
{
    char unk0x00[0x8];
    char aMember[1];                // +0x08
};

void sub_00000001412C0B70(void* pMember, int nValue);   // 0x00000001412C0B70

// 0x00000001412C4610
void sub_00000001412C4610(sub_00000001412C4610_Object* pObject, const int* pValue)
{
    return sub_00000001412C0B70(pObject->aMember, *pValue);
}
