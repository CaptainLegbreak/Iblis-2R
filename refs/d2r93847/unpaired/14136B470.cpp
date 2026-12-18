// Constructor: sets the vtable 0x141FB8698, initialises the member at +0x08 (0x141234800), then runs 0x14136BA40 on the object.
// Written from the disassembly as a plain function.

struct sub_000000014136B470_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000141FB8698;   // 0x0000000141FB8698
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_000000014136BA40(void* pObject);   // 0x000000014136BA40

// 0x000000014136B470
sub_000000014136B470_Object* sub_000000014136B470(sub_000000014136B470_Object* pObject)
{
    pObject->pVtable = &g_0000000141FB8698;
    sub_0000000141234800(pObject->aMember);
    sub_000000014136BA40(pObject);
    return pObject;
}
