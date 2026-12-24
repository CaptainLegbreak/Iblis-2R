class sub_00000001405D6C70
{
public:
    sub_00000001405D6C70();   // 0x00000001405D6C70

    int m_nValue;                   // +0x00
};
extern sub_00000001405D6C70 g_0000000141DCC860[];   // 0x0000000141DCC860

// 0x0000000140057240
// Stands for the compiler's dynamic initializer of the 2-element global array at 0x141DCC860 (its vector constructor loop).
void sub_0000000140057240()
{
    sub_00000001405D6C70* pObject = g_0000000141DCC860;
    unsigned long long nCount = 2;
    while (nCount--)
    {
        pObject->sub_00000001405D6C70::sub_00000001405D6C70();
        pObject++;
    }
}
