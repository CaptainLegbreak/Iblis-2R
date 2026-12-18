// Forwards to 0x14100D6D0 with the member at +0x18, the flag and a zero fourth argument. Written from the
// disassembly.

struct sub_000000014100DAA0_Object
{
    char _unk0x00[0x18];
    unsigned char aMember[0x8];                      // +0x18
};
void* sub_000000014100D6D0(void* pArg1, void* pArg2, bool bArg3, void* pArg4, void* pArg5, int nArg6, int nArg7);   // 0x000000014100D6D0
// iblis: differs the third argument is the forwarded flag here

// 0x000000014100DAA0
void* sub_000000014100DAA0(sub_000000014100DAA0_Object* pObject, bool bFlag, void* pArg3, int nArg4, int nArg5)
{
    return sub_000000014100D6D0(pObject, pObject->aMember, bFlag, nullptr, pArg3, nArg4, nArg5);
}
