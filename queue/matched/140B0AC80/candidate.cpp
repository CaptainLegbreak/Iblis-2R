struct Item { char pad[0x54]; int n; };

// 0x0000000140B0AC80
int sub_0000000140B0AC80(Item** a, Item** b)
{
    return (*b)->n > (*a)->n ? 1 : -1;
}
