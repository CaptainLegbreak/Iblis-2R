// Destroys the owned object at +0x10 (0x141C081E0, then operator delete of 0x160 bytes) when there is one. Written from the
// disassembly.

void sub_0000000141C081E0(void* pObject);   // 0x0000000141C081E0
void operator delete(void* pMemory, unsigned long long nSize) noexcept;   // 0x00000001407E63C0

struct sub_0000000141C084C0_Owner
{
    char _unk0x00[0x10];
    void* pObject;                                   // +0x10
};

// 0x0000000141C084C0
void sub_0000000141C084C0(sub_0000000141C084C0_Owner* pOwner)
{
    void* pObject = pOwner->pObject;
    if (pObject)
    {
        sub_0000000141C081E0(pObject);
        operator delete(pObject, 0x160);
    }
}
