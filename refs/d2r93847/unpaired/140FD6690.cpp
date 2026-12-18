// Runs 0x140FD5BD0 with the value at +0x16B8, then 0x140FD62C0 with the argument. Written from the disassembly.

struct sub_0000000140FD6690_Object
{
    char _unk0x0000[0x16B8];
    void* p16B8;                                     // +0x16B8
};

void sub_0000000140FD5BD0(sub_0000000140FD6690_Object* pObject, void* pArg, void* pValue);   // 0x0000000140FD5BD0
void sub_0000000140FD62C0(sub_0000000140FD6690_Object* pObject, void* pArg);   // 0x0000000140FD62C0

// 0x0000000140FD6690
void sub_0000000140FD6690(sub_0000000140FD6690_Object* pObject, void* pArg)
{
    sub_0000000140FD5BD0(pObject, pArg, pObject->p16B8);
    sub_0000000140FD62C0(pObject, pArg);
}
