// Forwards the arguments to 0x1410A6D60 with the object and its member at +0xC0. Written from the disassembly.

struct sub_00000001410C8460_Object
{
    char _unk0x00[0xC0];
    void* pC0;                                  // +0xC0
};

void sub_00000001410A6D60(sub_00000001410C8460_Object* pObject, void* pMember, int nArg2, int nArg3, int nArg4, int nArg5, void* pArg6);   // 0x00000001410A6D60

// 0x00000001410C8460
void sub_00000001410C8460(sub_00000001410C8460_Object* pObject, int nArg2, int nArg3, int nArg4, int nArg5, void* pArg6)
{
    sub_00000001410A6D60(pObject, pObject->pC0, nArg2, nArg3, nArg4, nArg5, pArg6);
}
