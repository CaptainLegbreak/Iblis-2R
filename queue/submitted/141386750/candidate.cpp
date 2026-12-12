// Accessor shape read from the disassembly.

void sub_0000000141386530(void* a0);   // 0x0000000141386530

struct sub_0000000141386750_Object
{
    char unk0x00[0x8];
    void* pInner;    // +0x8
};

// 0x0000000141386750
void sub_0000000141386750(sub_0000000141386750_Object* pObject)
{
    sub_0000000141386530(pObject->pInner);
}
