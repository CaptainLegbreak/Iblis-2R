// Scalar deleting destructor, written as a plain function (the compiler's ??_G cannot carry an address marker):
// runs the destructor 0x1408DD8D0 and frees the 0x3C8-byte object when bit 0 of the flags is set.

void sub_00000001408DD8D0(void* pObject);   // 0x00000001408DD8D0
void operator delete(void* pMemory, unsigned long long nSize) noexcept;   // 0x00000001407E63C0

// 0x00000001408DDBF0
void* sub_00000001408DDBF0(void* pObject, unsigned int nFlags)
{
    sub_00000001408DD8D0(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x3C8);
    }

    return pObject;
}
