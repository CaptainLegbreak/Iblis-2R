// Constructor: sets the vtable 0x14202A9B0, initialises the member at +0x08 (0x141234800), then runs 0x141834A40 on the object.
// Written from the disassembly as a plain function.

struct sub_000000014181E860_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_000000014202A9B0;   // 0x000000014202A9B0
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_0000000141834A40(void* pObject);   // 0x0000000141834A40

// 0x000000014181E860
sub_000000014181E860_Object* sub_000000014181E860(sub_000000014181E860_Object* pObject)
{
    pObject->pVtable = &g_000000014202A9B0;
    sub_0000000141234800(pObject->aMember);
    sub_0000000141834A40(pObject);
    return pObject;
}
