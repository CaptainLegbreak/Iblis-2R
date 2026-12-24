struct Data { int a; int b; };
struct Unit { int type; char pad[0xC]; Data* data; };

// 0x0000000140227100
int* sub_0000000140227100(Unit* u)
{
    if (u && u->type == 4 && u->data)
        return &u->data->b;
    return 0;
}
