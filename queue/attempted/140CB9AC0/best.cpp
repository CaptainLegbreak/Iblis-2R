struct Element_140CB9AC0
{
    char aData[0x28];
};

void sub_000000014005CBF0(Element_140CB9AC0* pElement);   // 0x000000014005CBF0
// iblis: differs called here as the element destructor of an inlined array destructor; its definition names the element by what it holds

struct Inner_140CB9AC0
{
    void* p00;                              // 0x00
    Element_140CB9AC0 aElements[16];        // 0x08
};

struct Object_140CB9AC0
{
    Element_140CB9AC0 aElements[16];        // 0x000
    Inner_140CB9AC0 tInner;                 // 0x280
};

// Destructor body: destroys the inner member's array (it starts right after the outer array), then the outer one.
// 0x0000000140CB9AC0
void sub_0000000140CB9AC0(Object_140CB9AC0* pObject)
{
    long long nFirst = 16;
    Element_140CB9AC0* pFirst = &pObject->aElements[16];
    long long nSecond = nFirst;
    Element_140CB9AC0* pSecond = &reinterpret_cast<Inner_140CB9AC0*>(pFirst)->aElements[16];
    do
    {
        --pSecond;
        sub_000000014005CBF0(pSecond);
    } while (--nSecond != 0);
    do
    {
        --pFirst;
        sub_000000014005CBF0(pFirst);
    } while (--nFirst != 0);
}
