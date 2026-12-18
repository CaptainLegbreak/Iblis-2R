// Forwards the buffer and size at +0x11BC8/+0x11BD8 to 0x140F119F0 with the constants 0x13 and 0xA0. Written from
// the disassembly.

struct sub_0000000140E34790_Object
{
    char _unk0x00000[0x11BC8];
    void* pData;                                     // +0x11BC8
    char _unk0x11BD0[0x8];
    int nSize;                                       // +0x11BD8
};

int sub_0000000140F119F0(void* pTarget, int nKind, void* pData, int nSize, int nArg5);   // 0x0000000140F119F0

// 0x0000000140E34790
int sub_0000000140E34790(sub_0000000140E34790_Object* pObject, void* pTarget)
{
    return sub_0000000140F119F0(pTarget, 0x13, pObject->pData, pObject->nSize, 0xA0);
}
