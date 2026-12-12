struct sub_0000000140646620_Object
{
    int nValue;
};

void sub_0000000140646620(void* pObject);   // 0x0000000140646620
extern sub_0000000140646620_Object g_0000000141EBBB50[];   // 0x0000000141EBBB50

// 0x0000000140057300
// Stands for the compiler's dynamic initializer of the 3-element global array at 0x141EBBB50 (its vector constructor loop).
void sub_0000000140057300()
{
    sub_0000000140646620_Object* pObject = g_0000000141EBBB50;
    unsigned long long nCount = 3;
    while (nCount--)
    {
        sub_0000000140646620(pObject++);
    }
}
