#include <utility>
class Base { public: virtual void Slot0(); };
class Element_140D27530 : public Base { public: unsigned char nFlag0; void* pFirst0; void* pLast0; void* pEnd0; unsigned char nFlag1; void* pFirst1; void* pLast1; void* pEnd1; unsigned char nFlag2; int nValue; unsigned char nFlag3; };

// 0x0000000140D27530
void sub_0000000140D27530(Element_140D27530* pLeft, Element_140D27530* pRight)
{
    std::swap(*pLeft, *pRight);
}
