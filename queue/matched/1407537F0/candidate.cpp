struct sub_00000001407537F0_Item
{
    char data[0x20];
};

struct sub_00000001407537F0_Iterator
{
    sub_00000001407537F0_Item* pItem;
};

class sub_00000001407537F0_List
{
public:
    sub_00000001407537F0_Iterator Second();

    sub_00000001407537F0_Item* m_pFirst;
};

// 0x00000001407537F0
sub_00000001407537F0_Iterator sub_00000001407537F0_List::Second()
{
    sub_00000001407537F0_Iterator it;
    it.pItem = m_pFirst + 1;
    return it;
}
