// Destructor body: resets the vtable to 0x141E78270, releases the handle at +0x8 (0x141A661A0), clears it and runs the base
// destructor 0x1410FFE20. Written from the disassembly as a plain function.

struct Unk_141138940;

struct sub_000000014114BF60_Object
{
    const void* pVtable;                             // +0x00

    void* pHandle;                                   // +0x8
};

extern const void* const g_0000000141E78270;   // 0x0000000141E78270
void sub_0000000141A661A0(void* pObject);   // 0x0000000141A661A0
void sub_00000001410FFE20(Unk_141138940* pThis);   // 0x00000001410FFE20

// 0x000000014114BF60
void sub_000000014114BF60(sub_000000014114BF60_Object* pObject)
{
    pObject->pVtable = &g_0000000141E78270;
    sub_0000000141A661A0(pObject->pHandle);
    pObject->pHandle = nullptr;
    sub_00000001410FFE20(reinterpret_cast<Unk_141138940*>(pObject));
}
