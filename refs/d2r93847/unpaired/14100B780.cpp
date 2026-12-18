// Frees the owned data (when the capacity at +0x10 has no top bit) and clears it, then frees the object itself,
// both through 0x1410079E0. Written from the disassembly.

struct sub_00000001410263D0_Object;

struct sub_000000014100B780_Self
{
    void* pData;                                     // +0x00
    char _unk0x08[0x8];
    long long nCapacity;                             // +0x10
};

void sub_00000001410079E0(sub_00000001410263D0_Object* pObject);   // 0x00000001410079E0

// 0x000000014100B780
void sub_000000014100B780(sub_000000014100B780_Self* pSelf)
{
    if (pSelf->nCapacity >= 0)
    {
        sub_00000001410079E0(static_cast<sub_00000001410263D0_Object*>(pSelf->pData));
        pSelf->pData = nullptr;
    }

    // non-original cast: 0x1410079E0's verified prototype names a specific object type
    sub_00000001410079E0(reinterpret_cast<sub_00000001410263D0_Object*>(pSelf));
}
