// Scalar deleting destructor of a 8-byte class whose destructor only resets the vtable, written as a plain
// function (the compiler's ??_G cannot carry an address marker): frees the object when bit 0 of the flags is set.

typedef unsigned long long size_t;

struct Unk_1400790A0
{
    const void* pVtable;   // +0x00
};

extern void* g_0000000141CB90B0;   // 0x0000000141CB90B0

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0

// 0x00000001400790A0
void* sub_00000001400790A0(Unk_1400790A0* pObject, unsigned int nFlags)
{
    pObject->pVtable = &g_0000000141CB90B0;
    if (nFlags & 1)
    {
        operator delete(pObject, 8);
    }

    return pObject;
}
