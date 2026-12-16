class sub_0000000140646620
{
public:
    sub_0000000140646620();   // 0x0000000140646620

    int m_nValue;                   // +0x00
};
extern sub_0000000140646620 g_0000000141EBBBB8[];   // 0x0000000141EBBBB8

// 0x0000000140057500
// Stands for the compiler's dynamic initializer of the 4-element global array at 0x141EBBBB8 (its vector constructor loop).
void sub_0000000140057500()
{
    sub_0000000140646620* pObject = g_0000000141EBBBB8;
    unsigned long long nCount = 4;
    while (nCount--)
    {
        pObject->sub_0000000140646620::sub_0000000140646620();
        pObject++;
    }
}
