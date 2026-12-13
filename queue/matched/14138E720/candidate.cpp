// Accessor shape read from the disassembly.

void sub_00000001413B19B0(void* a0);   // 0x00000001413B19B0

struct sub_000000014138E720_Object
{
    char unk0x00[0x8];
    void* pInner;    // +0x8
};

// 0x000000014138E720
void sub_000000014138E720(sub_000000014138E720_Object* pObject)
{
    sub_00000001413B19B0(pObject->pInner);
}
