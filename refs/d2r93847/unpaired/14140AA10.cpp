// D2R-only: resets, sets the state to 2 and restarts the object with no arguments. Written from the disassembly.

struct sub_000000014140A360_Object
{
    char _unk0x00[0x08];
    int nState;                                      // +0x08
};

void sub_0000000141380A60();   // 0x0000000141380A60
void sub_000000014140A360(sub_000000014140A360_Object* pObject, int nValue, void* pArg1, void* pArg2);   // 0x000000014140A360

// 0x000000014140AA10
void sub_000000014140AA10(sub_000000014140A360_Object* pObject)
{
    sub_0000000141380A60();
    pObject->nState = 2;
    sub_000000014140A360(pObject, 0, nullptr, nullptr);
}
