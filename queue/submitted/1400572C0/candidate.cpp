class sub_0000000140646620
{
public:
    sub_0000000140646620();   // 0x0000000140646620

    int m_nValue;                   // +0x00
};
extern sub_0000000140646620 g_0000000141EBBC50[];   // 0x0000000141EBBC50

// 0x00000001400572C0
// Stands for the compiler's dynamic initializer of the 3-element global array at 0x141EBBC50 (its vector constructor loop).
void sub_00000001400572C0()
{
    sub_0000000140646620* pObject = g_0000000141EBBC50;
    unsigned long long nCount = 3;
    while (nCount--)
    {
        pObject->sub_0000000140646620::sub_0000000140646620();
        pObject++;
    }
}
