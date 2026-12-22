struct Owner_162490;
int sub_0000000140162490(Owner_162490*, int); // 0x0000000140162490
struct Meta_1620A0
{
    char pad0[0x18];
    unsigned int id;
};
struct Node_1620A0
{
    Node_1620A0* next;
    int key;
    unsigned int padC;
    Meta_1620A0* meta;
};
struct Channel_1620A0
{
    unsigned long long count;
    Node_1620A0** buckets;
    char rest[0x1B8];
};
struct Owner_1620A0
{
    char pad0[0x40];
    Channel_1620A0 channels[1];
};
// Non-original observed forward hash iterator and channel stride456 prefix.
struct Iterator_1620A0
{
    Node_1620A0* node;
    Node_1620A0 **slot, **end;
    Iterator_1620A0(Node_1620A0** first, Node_1620A0** last) : node(*first), slot(first), end(last) { if (!(node > 0)) { for (++slot; slot < end; ++slot) { node = *slot; if (node) break; } } }
    __forceinline void Skip() { for (++slot; slot < end; ++slot) { node = *slot; if (node) break; } }
    Iterator_1620A0& operator++()
    {
        if (node > 0)
            node = node->next;
        if (!node)
        {
            for (++slot; slot < end; ++slot)
            {
                node = *slot;
                if (node)
                    break;
            }
        }
        return *this;
    }
    Iterator_1620A0 operator++(int)
    {
        auto previous = *this;
        ++*this;
        return previous;
    }
    explicit operator bool() const
    {
        return node != nullptr;
    }
};
// 0x00000001401620A0
int sub_00000001401620A0(Owner_1620A0* p, unsigned int channel, unsigned int id)
{
    int key = 0;
    auto& map = p->channels[channel];
    if (map.buckets)
    {
        Iterator_1620A0 it(map.buckets, map.buckets + map.count);
        for (; it; it++)
        {
            if (id == it.node->meta->id)
            {
                key = it.node->key;
                break;
            }
        }
    }
    return sub_0000000140162490((Owner_162490*)p, key);
}
