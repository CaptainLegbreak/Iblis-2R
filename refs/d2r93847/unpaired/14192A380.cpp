// Constructor: sets the vtable 0x142054B08, initialises the member at +0x08 (0x141234800), then runs 0x14192C430 on the object.
// Written from the disassembly as a plain function.

struct sub_000000014192A380_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000142054B08;   // 0x0000000142054B08
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_000000014192C430(void* pObject);   // 0x000000014192C430

// 0x000000014192A380
sub_000000014192A380_Object* sub_000000014192A380(sub_000000014192A380_Object* pObject)
{
    pObject->pVtable = &g_0000000142054B08;
    sub_0000000141234800(pObject->aMember);
    sub_000000014192C430(pObject);
    return pObject;
}
