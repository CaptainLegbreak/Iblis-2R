// Scalar deleting destructor, written as a plain function (the compiler's ??_G cannot carry an address marker):
// runs the destructor 0x14084C090 and frees the 0x258-byte object when bit 0 of the flags is set.

void sub_000000014084C090(void* pObject);   // 0x000000014084C090
void operator delete(void* pMemory, unsigned long long nSize) noexcept;   // 0x00000001407E63C0

// 0x000000014084C850
void* sub_000000014084C850(void* pObject, unsigned int nFlags)
{
    sub_000000014084C090(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x258);
    }

    return pObject;
}
