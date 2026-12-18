// Copies the 32-byte rectangle at +0x1D8 to +0x258, runs 0x140A3A880 on the member at +0x2D8 and returns true.
// Written from the disassembly.

struct sub_0000000140AFB3F0_Half
{
    float aValues[4];
};

struct sub_0000000140AFB3F0_Rect
{
    sub_0000000140AFB3F0_Half tFirst;
    sub_0000000140AFB3F0_Half tSecond;
};

struct sub_0000000140AFB3F0_Object
{
    char _unk0x000[0x1D8];
    sub_0000000140AFB3F0_Rect tSource;               // +0x1D8
    char _unk0x1F8[0x60];
    sub_0000000140AFB3F0_Rect tTarget;               // +0x258
    char _unk0x278[0x60];
    unsigned char aMember2D8[0x8];                   // +0x2D8
};

void sub_0000000140A3A880(void* pObject);   // 0x0000000140A3A880

// 0x0000000140AFB3F0
bool sub_0000000140AFB3F0(sub_0000000140AFB3F0_Object* pObject)
{
    pObject->tTarget.tFirst = pObject->tSource.tFirst;
    pObject->tTarget.tSecond = pObject->tSource.tSecond;
    sub_0000000140A3A880(pObject->aMember2D8);
    return true;
}
