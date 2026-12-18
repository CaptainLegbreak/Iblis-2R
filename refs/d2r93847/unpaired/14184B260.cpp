// Constructor: sets the vtable 0x14202FF88, initialises the member at +0x08 (0x141234800), then runs 0x14184D330 on the object.
// Written from the disassembly as a plain function.

struct sub_000000014184B260_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_000000014202FF88;   // 0x000000014202FF88
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_000000014184D330(void* pObject);   // 0x000000014184D330

// 0x000000014184B260
sub_000000014184B260_Object* sub_000000014184B260(sub_000000014184B260_Object* pObject)
{
    pObject->pVtable = &g_000000014202FF88;
    sub_0000000141234800(pObject->aMember);
    sub_000000014184D330(pObject);
    return pObject;
}
