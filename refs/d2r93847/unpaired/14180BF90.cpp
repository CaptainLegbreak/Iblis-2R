// Owning pointer destructor: destroys the held 0x18-byte object (0x14180BF20) and frees it. Written from the
// disassembly.

struct sub_000000014180BF90_Object;

void sub_000000014180BF20(sub_000000014180BF90_Object* pObject);   // 0x000000014180BF20
void operator delete(void* pMemory, unsigned long long nSize) noexcept;   // 0x00000001407E63C0

// 0x000000014180BF90
void sub_000000014180BF90(sub_000000014180BF90_Object** ppObject)
{
    sub_000000014180BF90_Object* pObject = *ppObject;
    if (pObject)
    {
        sub_000000014180BF20(pObject);
        operator delete(pObject, 0x18);
    }
}
