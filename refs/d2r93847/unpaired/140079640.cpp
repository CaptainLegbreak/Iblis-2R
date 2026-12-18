// Scalar deleting destructor of a 0x10-byte class whose destructor only resets the vtable, written as a plain
// function (the compiler's ??_G cannot carry an address marker): frees the object when bit 0 of the flags is set.

typedef unsigned long long size_t;

struct Unk_140079640
{
    const void* pVtable;   // +0x00
};

extern const void* const g_0000000141E301C0;   // 0x0000000141E301C0

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0

// 0x0000000140079640
void* sub_0000000140079640(Unk_140079640* pObject, unsigned int nFlags)
{
    pObject->pVtable = &g_0000000141E301C0;
    if (nFlags & 1)
    {
        operator delete(pObject, 0x10);
    }

    return pObject;
}
