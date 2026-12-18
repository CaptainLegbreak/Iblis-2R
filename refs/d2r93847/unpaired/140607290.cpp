// Scalar deleting destructor, written as a plain function (the compiler's ??_G cannot carry an address marker):
// runs the destructor 0x14007C230 and frees the 0x60-byte object when bit 0 of the flags is set.

void sub_000000014007C230(void* pObject);   // 0x000000014007C230
void operator delete(void* pMemory, unsigned long long nSize) noexcept;   // 0x00000001407E63C0

// 0x0000000140607290
void* sub_0000000140607290(void* pObject, unsigned int nFlags)
{
    sub_000000014007C230(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x60);
    }

    return pObject;
}
