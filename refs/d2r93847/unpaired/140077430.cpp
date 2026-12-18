// Scalar deleting destructor of a 0x10-byte class whose destructor only resets the vtable, written as a plain
// function (the compiler's ??_G cannot carry an address marker): frees the object when bit 0 of the flags is set.

typedef unsigned long long size_t;

struct Unk_140077430
{
    const void* pVtable;   // +0x00
};

extern const void* const g_0000000141CB8A18;   // 0x0000000141CB8A18

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0

// 0x0000000140077430
void* sub_0000000140077430(Unk_140077430* pObject, unsigned int nFlags)
{
    pObject->pVtable = &g_0000000141CB8A18;
    if (nFlags & 1)
    {
        operator delete(pObject, 0x10);
    }

    return pObject;
}
