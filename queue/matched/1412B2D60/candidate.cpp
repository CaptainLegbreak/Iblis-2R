// Forwards the member at +0x08 and the referenced value to sub_00000001412B14E0.

struct sub_00000001412B2D60_Object
{
    char unk0x00[0x8];
    char aMember[1];                // +0x08
};

void sub_00000001412B14E0(void* pMember, int nValue);   // 0x00000001412B14E0

// 0x00000001412B2D60
void sub_00000001412B2D60(sub_00000001412B2D60_Object* pObject, const int* pValue)
{
    return sub_00000001412B14E0(pObject->aMember, *pValue);
}
