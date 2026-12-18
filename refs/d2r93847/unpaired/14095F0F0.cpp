// Scalar deleting destructor, written as a plain function (the compiler's ??_G cannot carry an address marker):
// runs the destructor 0x14095E0F0 and frees the 0x50-byte object when bit 0 of the flags is set.

void sub_000000014095E0F0(void* pObject);   // 0x000000014095E0F0
void operator delete(void* pMemory, unsigned long long nSize) noexcept;   // 0x00000001407E63C0

// 0x000000014095F0F0
void* sub_000000014095F0F0(void* pObject, unsigned int nFlags)
{
    sub_000000014095E0F0(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x50);
    }

    return pObject;
}
