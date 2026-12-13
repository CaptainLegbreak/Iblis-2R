struct Obj { char pad[0x14]; bool started; int count; void* last; };

// 0x00000001415010C0
void sub_00000001415010C0(Obj* o, void** p)
{
    if (o->started) {
        ++o->count;
        o->last = *p;
    } else {
        o->started = true;
        o->count = 0;
        o->last = *p;
    }
}
