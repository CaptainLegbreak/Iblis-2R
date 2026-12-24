// Erases every element: erase(begin(), end()).
class Vector_1404AA0D0;

struct ConstIterator_1404AA0D0
{
    Vector_1404AA0D0* pOwner;   // 0x00
    void* pItem;                // 0x08
};

struct Iterator_1404AA0D0 : ConstIterator_1404AA0D0
{
};

class Vector_1404AA0D0
{
public:
    void* pFirst;               // 0x00
    void* pLast;                // 0x08

    Iterator_1404AA0D0 begin() { Iterator_1404AA0D0 tIt; tIt.pOwner = this; tIt.pItem = pFirst; return tIt; }
    Iterator_1404AA0D0 end() { Iterator_1404AA0D0 tIt; tIt.pOwner = this; tIt.pItem = pLast; return tIt; }

    Iterator_1404AA0D0 sub_00000001404AA540(ConstIterator_1404AA0D0 tFirst, ConstIterator_1404AA0D0 tLast);   // 0x00000001404AA540
    void sub_00000001404AA0D0();
};

// 0x00000001404AA0D0
void Vector_1404AA0D0::sub_00000001404AA0D0()
{
    sub_00000001404AA540(begin(), end());
}
