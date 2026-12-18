// Destructor body: resets the vtable to 0x141E67248, releases the handle at +0x18 (0x141A64A20), clears it and runs the base
// destructor 0x1410FFE20. Written from the disassembly as a plain function.

struct Unk_141138940;

struct sub_0000000141121400_Object
{
    const void* pVtable;                             // +0x00
    char _unk0x08[0x18 - 0x8];
    void* pHandle;                                   // +0x18
};

extern const void* const g_0000000141E67248;   // 0x0000000141E67248
void sub_0000000141A64A20(void* pObject);   // 0x0000000141A64A20
void sub_00000001410FFE20(Unk_141138940* pThis);   // 0x00000001410FFE20

// 0x0000000141121400
void sub_0000000141121400(sub_0000000141121400_Object* pObject)
{
    pObject->pVtable = &g_0000000141E67248;
    sub_0000000141A64A20(pObject->pHandle);
    pObject->pHandle = nullptr;
    sub_00000001410FFE20(reinterpret_cast<Unk_141138940*>(pObject));
}
