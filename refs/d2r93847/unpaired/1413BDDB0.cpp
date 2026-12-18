// True when the flag at +0x100 is set and either 0x140092A10 holds or the flag at +0x108 is clear. Written from the
// disassembly.

bool sub_0000000140092A10();   // 0x0000000140092A10

struct sub_00000001413BDDB0_Object
{
    char _unk0x000[0x100];
    bool b100;                                       // +0x100
    char _unk0x101[0x7];
    bool b108;                                       // +0x108
};

// 0x00000001413BDDB0
bool sub_00000001413BDDB0(sub_00000001413BDDB0_Object* pObject)
{
    if ((sub_0000000140092A10() || !pObject->b108) && pObject->b100)
        return true;
    return false;
}
