class sub_0000000140646620
{
public:
    sub_0000000140646620();   // 0x0000000140646620

    int m_nValue;                   // +0x00
};
extern sub_0000000140646620 g_0000000141EBBBF0[];   // 0x0000000141EBBBF0

// 0x0000000140057600
// Stands for the compiler's dynamic initializer of the 5-element global array at 0x141EBBBF0 (its vector constructor loop).
void sub_0000000140057600()
{
    sub_0000000140646620* pObject = g_0000000141EBBBF0;
    unsigned long long nCount = 5;
    while (nCount--)
    {
        pObject->sub_0000000140646620::sub_0000000140646620();
        pObject++;
    }
}
