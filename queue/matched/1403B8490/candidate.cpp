struct Unit
{
    char pad[8];
    unsigned id;
};
struct Entry
{
    Unit* index;
    unsigned score;
};
inline unsigned Id(Unit* u)
{
    if (!u)
        return ~0u;
    return u->id;
}
inline bool Less(const Entry& a, const Entry& b)
{
    const unsigned& left = a.score;
    const unsigned& right = b.score;
    return left < right || (left <= right && Id(a.index) < Id(b.index));
}
// 0x00000001403B8490
const Entry* sub_00000001403B8490(const Entry* a, const Entry* b, const Entry* c)
{
    const Entry*& l_c = c;
    if (Less(*a, *b))
    {
        if (Less(*b, *l_c))
            return b;
        if (Less(*a, *l_c))
            return l_c;
        return a;
    }
    if (Less(*a, *l_c))
        return a;
    if (Less(*b, *l_c))
        return l_c;
    return b;
}
