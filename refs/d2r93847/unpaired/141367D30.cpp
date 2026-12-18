// Constructor: sets the vtable 0x141FB7DF8, initialises the member at +0x08 (0x141234800), then runs 0x1413695F0 on the object.
// Written from the disassembly as a plain function.

struct sub_0000000141367D30_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000141FB7DF8;   // 0x0000000141FB7DF8
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_00000001413695F0(void* pObject);   // 0x00000001413695F0

// 0x0000000141367D30
sub_0000000141367D30_Object* sub_0000000141367D30(sub_0000000141367D30_Object* pObject)
{
    pObject->pVtable = &g_0000000141FB7DF8;
    sub_0000000141234800(pObject->aMember);
    sub_00000001413695F0(pObject);
    return pObject;
}
