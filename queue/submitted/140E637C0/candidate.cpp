struct D2Object140E637C0Strc
{
    char pad0x00[0x750];
    void* p750;                         // 0x750
    char pad0x758[0x18E8 - 0x758];
    void* p18E8;                        // 0x18E8
};

void sub_000000014000287E(void* p750, void* p18E8, int nValue);   // 0x000000014000287E

// 0x0000000140E637C0
void sub_0000000140E637C0(D2Object140E637C0Strc* pObject, int nValue)
{
    sub_000000014000287E(pObject->p750, pObject->p18E8, nValue);
}
