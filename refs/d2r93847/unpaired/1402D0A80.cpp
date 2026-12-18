// Scalar deleting destructor of a 0x108-byte class with a trivial destructor, written as a plain function
// (the compiler's ??_G cannot carry an address marker): frees the object when bit 0 of the flags is set.

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0

// 0x00000001402D0A80
void* sub_00000001402D0A80(void* pObject, unsigned int nFlags)
{
    if (nFlags & 1)
    {
        operator delete(pObject, 0x108);
    }

    return pObject;
}
