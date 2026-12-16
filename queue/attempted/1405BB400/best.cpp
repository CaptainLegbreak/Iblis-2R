struct Member_1405BB400 { long long data[11]; };
struct Entry_1405BB400
{
    Member_1405BB400 first, second;
    unsigned char state, value;
    bool present;
};
void sub_000000014051EDB0(Member_1405BB400*, const Member_1405BB400*); // 0x14051EDB0

// 0x00000001405BB400
Entry_1405BB400* sub_00000001405BB400(void*, const Entry_1405BB400* first, const Entry_1405BB400* last, Entry_1405BB400* out)
{
    for (auto cursor = reinterpret_cast<const char*>(first); cursor != reinterpret_cast<const char*>(last); cursor += sizeof(*first), ++out)
    {
        first = reinterpret_cast<const Entry_1405BB400*>(cursor);
        sub_000000014051EDB0(&out->first, &first->first);
        sub_000000014051EDB0(&out->second, &first->second);
        out->state = first->state;
        out->present = first->present;
        if (out->present)
            out->value = first->value;
    }
    return out;
}
