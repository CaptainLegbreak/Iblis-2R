struct Item { char pad[0x54]; int n; };

// 0x0000000140B84BF0
int sub_0000000140B84BF0(Item** a, Item** b)
{
    return (*b)->n > (*a)->n ? 1 : -1;
}
