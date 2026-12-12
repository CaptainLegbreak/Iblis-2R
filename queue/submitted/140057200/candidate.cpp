struct sub_0000000140646620_Object
{
    int nValue;
};

void sub_0000000140646620(void* pObject);   // 0x0000000140646620
extern sub_0000000140646620_Object g_0000000141EBBC08[];   // 0x0000000141EBBC08

// 0x0000000140057200
// Stands for the compiler's dynamic initializer of the 2-element global array at 0x141EBBC08 (its vector constructor loop).
void sub_0000000140057200()
{
    sub_0000000140646620_Object* pObject = g_0000000141EBBC08;
    unsigned long long nCount = 2;
    while (nCount--)
    {
        sub_0000000140646620(pObject++);
    }
}
