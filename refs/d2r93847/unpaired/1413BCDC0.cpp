// 0x00000001413BCDC0  scalar deleting destructor of a 0x2E88-byte class
// Written as a plain function (the compiler's ??_G cannot carry an address marker): runs the destructor
// (0x1413BCB70), then frees the object when bit 0 of the flags is set.

typedef unsigned long long size_t;

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
void sub_00000001413BCB70(void* pObject);   // 0x00000001413BCB70

// 0x00000001413BCDC0
void* sub_00000001413BCDC0(void* pObject, unsigned int nFlags)
{
    sub_00000001413BCB70(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x2E88);
    }

    return pObject;
}
