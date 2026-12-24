struct Array { char pad[0x38]; Array* prev; Array* next; };
void sub_0000000140C25FE0(Array* owner, Array* n);   // 0x0000000140C25FE0

// 0x0000000140C1F490
void sub_0000000140C1F490(Array* n)
{
    if (n->prev)
        n->prev->next = n->next;
    if (n->next)
        n->next->prev = n->prev;
    sub_0000000140C25FE0(n, n);
}
