// 0x000000014139BC40  scalar deleting destructor of a 0x150-byte class
// Written as a plain function (the compiler's ??_G cannot carry an address marker): runs the destructor
// (0x14139B380), then frees the object when bit 0 of the flags is set.

typedef unsigned long long size_t;

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
void sub_000000014139B380(void* pObject);   // 0x000000014139B380

// 0x000000014139BC40
void* sub_000000014139BC40(void* pObject, unsigned int nFlags)
{
    sub_000000014139B380(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x150);
    }

    return pObject;
}
