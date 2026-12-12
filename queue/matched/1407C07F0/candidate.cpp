// Written from the disassembly.

struct Object
{
    char unk0[0x28];
    bool bFlag;   // +0x28
};

// Clears the flag and returns the object, as a constructor does.
// 0x00000001407C07F0
Object* sub_00000001407C07F0(Object* pThis)
{
    pThis->bFlag = false;
    return pThis;
}
