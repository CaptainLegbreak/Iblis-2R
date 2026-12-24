#include <utility>
class Base { public: virtual void Slot0(); };
class Element_140CA4920 : public Base { public: unsigned char nFlag0; void* pFirst0; void* pLast0; void* pEnd0; unsigned char nFlag1; void* pFirst1; void* pLast1; void* pEnd1; unsigned char nFlag2; int nValue; unsigned char nFlag3; };

// 0x0000000140CA4920
void sub_0000000140CA4920(Element_140CA4920* pLeft, Element_140CA4920* pRight)
{
    std::swap(*pLeft, *pRight);
}
