struct Data { char pad[0x1C]; int n; };
struct Unit { int type; char pad[0xC]; Data* data; };

// 0x00000001401A81E0
void sub_00000001401A81E0(Unit* u)
{
    if (u && u->type == 1 && u->data)
        u->data->n = 0;
}
