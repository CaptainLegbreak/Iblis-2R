// Accessor shape read from the disassembly.

struct Owner_1412ED900;
void sub_00000001412ED900(Owner_1412ED900* pThis);   // 0x00000001412ED900

struct sub_00000001412EB850_Object
{
    char unk0x00[0x8];
    void* pInner;    // +0x8
};

// 0x00000001412EB850
void sub_00000001412EB850(sub_00000001412EB850_Object* pObject)
{
    sub_00000001412ED900((Owner_1412ED900*)pObject->pInner);
}
