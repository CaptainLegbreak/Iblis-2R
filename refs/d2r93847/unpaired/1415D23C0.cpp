// 0x00000001415D23C0  scalar deleting destructor of a 0x330-byte class
// Written as a plain function (the compiler's ??_G cannot carry an address marker): the inlined destructor only
// resets the vtable of the base at +0x1C0 (0x141FEBEE0); the object is freed when bit 0 of the flags is set.

typedef unsigned long long size_t;

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
extern const void* const g_0000000141FEBEE0[];   // 0x0000000141FEBEE0

struct sub_00000001415D23C0_Object
{
    char _unk0x000[0x1C0];
    const void* const* pBaseVtable;                    // +0x1C0
};

// 0x00000001415D23C0
void* sub_00000001415D23C0(sub_00000001415D23C0_Object* pObject, unsigned int nFlags)
{
    pObject->pBaseVtable = g_0000000141FEBEE0;
    if (nFlags & 1)
    {
        operator delete(pObject, 0x330);
    }

    return pObject;
}
