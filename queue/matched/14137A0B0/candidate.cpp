// Accessor shape read from the disassembly.

struct Owner_14137C150;
void sub_000000014137C150(Owner_14137C150* pThis);   // 0x000000014137C150

struct sub_000000014137A0B0_Object
{
    char unk0x00[0x8];
    void* pInner;    // +0x8
};

// 0x000000014137A0B0
void sub_000000014137A0B0(sub_000000014137A0B0_Object* pObject)
{
    sub_000000014137C150((Owner_14137C150*)pObject->pInner);
}
