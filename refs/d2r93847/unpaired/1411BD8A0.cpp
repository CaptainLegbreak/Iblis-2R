// Runs 0x1411C0660 on the object, then 0x1412399F0 on its member at +0x18 (tail call).

struct sub_00000001411BD8A0_Object
{
    char _unk0x00[0x18];
    char tMember;                                    // +0x18
};

void sub_00000001411C0660(sub_00000001411BD8A0_Object* pObject);   // 0x00000001411C0660
void sub_00000001412399F0(void* pMember);   // 0x00000001412399F0

// 0x00000001411BD8A0
void sub_00000001411BD8A0(sub_00000001411BD8A0_Object* pObject)
{
    sub_00000001411C0660(pObject);
    sub_00000001412399F0(&pObject->tMember);
}
