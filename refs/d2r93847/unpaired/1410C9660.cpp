// Forwards the arguments to 0x1410A6640 with the object and its member at +0xB8. Written from the disassembly.

struct sub_00000001410C9660_Object
{
    char _unk0x00[0xB8];
    void* pB8;                                  // +0xB8
};

void sub_00000001410A6640(sub_00000001410C9660_Object* pObject, void* pMember, int nArg2, int nArg3, int nArg4, int nArg5, void* pArg6);   // 0x00000001410A6640

// 0x00000001410C9660
void sub_00000001410C9660(sub_00000001410C9660_Object* pObject, int nArg2, int nArg3, int nArg4, int nArg5, void* pArg6)
{
    sub_00000001410A6640(pObject, pObject->pB8, nArg2, nArg3, nArg4, nArg5, pArg6);
}
