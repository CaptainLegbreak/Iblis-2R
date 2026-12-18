// Owning pointer destructor: destroys the held 0x38-byte object (0x141160B00) and frees it. Written from the
// disassembly.

struct sub_000000014114FD00_Object;

void sub_0000000141160B00(sub_000000014114FD00_Object* pObject);   // 0x0000000141160B00
void operator delete(void* pMemory, unsigned long long nSize) noexcept;   // 0x00000001407E63C0

// 0x000000014114FD00
void sub_000000014114FD00(sub_000000014114FD00_Object** ppObject)
{
    sub_000000014114FD00_Object* pObject = *ppObject;
    if (pObject)
    {
        sub_0000000141160B00(pObject);
        operator delete(pObject, 0x38);
    }
}
