// Accessor shape read from the disassembly.

void sub_0000000141086F90(void* a0);   // 0x0000000141086F90

struct sub_000000014108A880_Object
{
    char unk0x00[0x8];
    void* pInner;    // +0x8
};

// 0x000000014108A880
void sub_000000014108A880(sub_000000014108A880_Object* pObject)
{
    sub_0000000141086F90(pObject->pInner);
}
