// Constructor: sets the vtable 0x142053FE0, constructs the members at +0x08 (0x141B20A20) and +0x30 (0x141234800),
// then runs 0x141928C60. Written from the disassembly.

struct sub_0000000141927870_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember08[0x28];                   // +0x08
    unsigned char aMember30[0x8];                    // +0x30
};

extern const void* const g_0000000142053FE0;   // 0x0000000142053FE0
void sub_0000000141B20A20(void* pMember);   // 0x0000000141B20A20
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_0000000141928C60(sub_0000000141927870_Object* pObject);   // 0x0000000141928C60

// 0x0000000141927870
sub_0000000141927870_Object* sub_0000000141927870(sub_0000000141927870_Object* pObject)
{
    pObject->pVtable = &g_0000000142053FE0;
    sub_0000000141B20A20(pObject->aMember08);
    sub_0000000141234800(pObject->aMember30);
    sub_0000000141928C60(pObject);
    return pObject;
}
