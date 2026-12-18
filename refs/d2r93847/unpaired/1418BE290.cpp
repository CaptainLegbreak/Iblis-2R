// Constructor: sets the vtable 0x1420447E0, initialises the member at +0x08 (0x141234800), then runs 0x1418BEA40 on the object.
// Written from the disassembly as a plain function.

struct sub_00000001418BE290_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_00000001420447E0;   // 0x00000001420447E0
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_00000001418BEA40(void* pObject);   // 0x00000001418BEA40

// 0x00000001418BE290
sub_00000001418BE290_Object* sub_00000001418BE290(sub_00000001418BE290_Object* pObject)
{
    pObject->pVtable = &g_00000001420447E0;
    sub_0000000141234800(pObject->aMember);
    sub_00000001418BEA40(pObject);
    return pObject;
}
