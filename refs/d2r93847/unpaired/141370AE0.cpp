// Constructor: sets the vtable 0x141FB9438, initialises the member at +0x08 (0x141234800), then runs 0x141371440 on the object.
// Written from the disassembly as a plain function.

struct sub_0000000141370AE0_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000141FB9438;   // 0x0000000141FB9438
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_0000000141371440(void* pObject);   // 0x0000000141371440

// 0x0000000141370AE0
sub_0000000141370AE0_Object* sub_0000000141370AE0(sub_0000000141370AE0_Object* pObject)
{
    pObject->pVtable = &g_0000000141FB9438;
    sub_0000000141234800(pObject->aMember);
    sub_0000000141371440(pObject);
    return pObject;
}
