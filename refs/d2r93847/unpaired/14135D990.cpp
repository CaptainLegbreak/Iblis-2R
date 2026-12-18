// Constructor: sets the vtable 0x141FB6608, initialises the member at +0x08 (0x141234800), then runs 0x14135F750 on the object.
// Written from the disassembly as a plain function.

struct sub_000000014135D990_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000141FB6608;   // 0x0000000141FB6608
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_000000014135F750(void* pObject);   // 0x000000014135F750

// 0x000000014135D990
sub_000000014135D990_Object* sub_000000014135D990(sub_000000014135D990_Object* pObject)
{
    pObject->pVtable = &g_0000000141FB6608;
    sub_0000000141234800(pObject->aMember);
    sub_000000014135F750(pObject);
    return pObject;
}
