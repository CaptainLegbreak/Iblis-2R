// Erases every element: erase(begin(), end()).
class Vector_140518380;

struct ConstIterator_140518380
{
    Vector_140518380* pOwner;   // 0x00
    void* pItem;                // 0x08
};

struct Iterator_140518380 : ConstIterator_140518380
{
};

class Vector_140518380
{
public:
    void* pFirst;               // 0x00
    void* pLast;                // 0x08

    Iterator_140518380 begin() { Iterator_140518380 tIt; tIt.pOwner = this; tIt.pItem = pFirst; return tIt; }
    Iterator_140518380 end() { Iterator_140518380 tIt; tIt.pOwner = this; tIt.pItem = pLast; return tIt; }

    Iterator_140518380 sub_00000001405187F0(ConstIterator_140518380 tFirst, ConstIterator_140518380 tLast);   // 0x00000001405187F0
    void sub_0000000140518380();
};

// 0x0000000140518380
void Vector_140518380::sub_0000000140518380()
{
    sub_00000001405187F0(begin(), end());
}
