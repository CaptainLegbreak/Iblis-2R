struct Data { char pad[0xA]; short s; };
struct Unit { int type; char pad[0xC]; Data* data; };

// 0x000000014028FBD0
int sub_000000014028FBD0(Unit* u)
{
    if (u && u->type == 3 && u->data)
        return u->data->s;
    return 0;
}
