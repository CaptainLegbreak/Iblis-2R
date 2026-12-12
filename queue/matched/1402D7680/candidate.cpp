struct Data { char pad[0xE]; short s; };
struct Unit { int type; char pad[0xC]; Data* data; };

// 0x00000001402D7680
int sub_00000001402D7680(Unit* u)
{
    if (u && u->type == 3 && u->data)
        return u->data->s;
    return 0;
}
