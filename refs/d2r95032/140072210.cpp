struct Data { char pad[0x1C]; int n; char pad2[0x108 - 0x20]; void* p; };
struct Unit { char pad[0x88]; Data* d; };

// 0x0000000140072210
void sub_0000000140072210(Unit* u)
{
    if (u && u->d && u->d->n < 0)
        u->d->p = 0;
}
