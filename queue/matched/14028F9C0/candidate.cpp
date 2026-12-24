struct Data { char pad[0xC]; short s; };
struct Unit { int type; char pad[0xC]; Data* data; };

// 0x000000014028F9C0
int sub_000000014028F9C0(Unit* u)
{
    if (u && u->type == 3 && u->data)
        return u->data->s;
    return 0;
}
