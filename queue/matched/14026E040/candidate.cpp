struct Data { int a; int b; };
struct Unit { int type; char pad[0xC]; Data* data; };

// 0x000000014026E040
int* sub_000000014026E040(Unit* u)
{
    if (u && u->type == 4 && u->data)
        return &u->data->b;
    return 0;
}
