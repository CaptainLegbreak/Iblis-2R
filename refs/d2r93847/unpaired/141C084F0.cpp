// Destroys the owned object at +0x10 (0x141C083A0, then operator delete of 0x88 bytes) when there is one. Written from the
// disassembly.

void sub_0000000141C083A0(void* pObject);   // 0x0000000141C083A0
void operator delete(void* pMemory, unsigned long long nSize) noexcept;   // 0x00000001407E63C0

struct sub_0000000141C084F0_Owner
{
    char _unk0x00[0x10];
    void* pObject;                                   // +0x10
};

// 0x0000000141C084F0
void sub_0000000141C084F0(sub_0000000141C084F0_Owner* pOwner)
{
    void* pObject = pOwner->pObject;
    if (pObject)
    {
        sub_0000000141C083A0(pObject);
        operator delete(pObject, 0x88);
    }
}
