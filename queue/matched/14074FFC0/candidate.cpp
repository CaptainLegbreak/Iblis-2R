// Written from the disassembly.

struct Object
{
    char unk0[0x28];
    bool bFlag;   // +0x28
};

// Clears the flag and returns the object, as a constructor does.
// 0x000000014074FFC0
Object* sub_000000014074FFC0(Object* pThis)
{
    pThis->bFlag = false;
    return pThis;
}
