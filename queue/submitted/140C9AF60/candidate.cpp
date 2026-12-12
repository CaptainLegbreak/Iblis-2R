struct Node { char pad[0x38]; Node* prev; Node* next; };
void sub_0000000140CA1AF0(Node* owner, Node* n);   // 0x0000000140CA1AF0

// 0x0000000140C9AF60
void sub_0000000140C9AF60(Node* n)
{
    if (n->prev)
        n->prev->next = n->next;
    if (n->next)
        n->next->prev = n->prev;
    sub_0000000140CA1AF0(n, n);
}
