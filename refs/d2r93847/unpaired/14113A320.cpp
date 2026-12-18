// Destructor: resets the vtable 0x141E6DD10, destroys the members at +0x158 (0x1411004E0) and +0x78 (0x141117FD0),
// then runs the base destructor 0x141138850. Written from the disassembly.

struct sub_000000014113A320_Object
{
    const void* pVtable;                             // +0x00
    char _unk0x08[0x70];
    unsigned char aMember78[0xE0];                   // +0x78
    unsigned char aMember158[0x8];                   // +0x158
};

extern const void* const g_0000000141E6DD10;   // 0x0000000141E6DD10
void sub_00000001411004E0(void* pMember);   // 0x00000001411004E0
void sub_0000000141117FD0(void* pMember);   // 0x0000000141117FD0
void sub_0000000141138850(sub_000000014113A320_Object* pObject);   // 0x0000000141138850

// 0x000000014113A320
void sub_000000014113A320(sub_000000014113A320_Object* pObject)
{
    pObject->pVtable = &g_0000000141E6DD10;
    sub_00000001411004E0(pObject->aMember158);
    sub_0000000141117FD0(pObject->aMember78);
    sub_0000000141138850(pObject);
}
