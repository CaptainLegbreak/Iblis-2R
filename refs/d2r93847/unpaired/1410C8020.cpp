// Forwards the arguments to 0x1410A62B0 with the object and its member at +0xC0. Written from the disassembly.

struct sub_00000001410C8020_Object
{
    char _unk0x00[0xC0];
    void* pC0;                                  // +0xC0
};

void sub_00000001410A62B0(sub_00000001410C8020_Object* pObject, void* pMember, int nArg2, int nArg3, int nArg4, int nArg5, void* pArg6);   // 0x00000001410A62B0

// 0x00000001410C8020
void sub_00000001410C8020(sub_00000001410C8020_Object* pObject, int nArg2, int nArg3, int nArg4, int nArg5, void* pArg6)
{
    sub_00000001410A62B0(pObject, pObject->pC0, nArg2, nArg3, nArg4, nArg5, pArg6);
}
