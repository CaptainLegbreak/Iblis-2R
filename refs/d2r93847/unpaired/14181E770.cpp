// Constructor: sets the vtable 0x14202BD48, initialises the member at +0x08 (0x141234800), then runs 0x1418348B0 on the object.
// Written from the disassembly as a plain function.

struct sub_000000014181E770_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_000000014202BD48;   // 0x000000014202BD48
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_00000001418348B0(void* pObject);   // 0x00000001418348B0

// 0x000000014181E770
sub_000000014181E770_Object* sub_000000014181E770(sub_000000014181E770_Object* pObject)
{
    pObject->pVtable = &g_000000014202BD48;
    sub_0000000141234800(pObject->aMember);
    sub_00000001418348B0(pObject);
    return pObject;
}
