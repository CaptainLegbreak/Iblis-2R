class sub_00000001405D6C70
{
public:
    sub_00000001405D6C70();   // 0x00000001405D6C70

    int m_nValue;                   // +0x00
};
extern sub_00000001405D6C70 g_0000000141DCC7F8[];   // 0x0000000141DCC7F8

// 0x00000001400574C0
// Stands for the compiler's dynamic initializer of the 5-element global array at 0x141DCC7F8 (its vector constructor loop).
void sub_00000001400574C0()
{
    sub_00000001405D6C70* pObject = g_0000000141DCC7F8;
    unsigned long long nCount = 5;
    while (nCount--)
    {
        pObject->sub_00000001405D6C70::sub_00000001405D6C70();
        pObject++;
    }
}
