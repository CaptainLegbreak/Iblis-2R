class sub_0000000140646620
{
public:
    sub_0000000140646620();   // 0x0000000140646620

    int m_nValue;                   // +0x00
};
extern sub_0000000140646620 g_0000000141EBBCC0[];   // 0x0000000141EBBCC0

// 0x0000000140057240
// Stands for the compiler's dynamic initializer of the 2-element global array at 0x141EBBCC0 (its vector constructor loop).
void sub_0000000140057240()
{
    sub_0000000140646620* pObject = g_0000000141EBBCC0;
    unsigned long long nCount = 2;
    while (nCount--)
    {
        pObject->sub_0000000140646620::sub_0000000140646620();
        pObject++;
    }
}
