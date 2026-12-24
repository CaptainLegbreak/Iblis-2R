struct Obj { char pad[0x14]; bool started; int count; void* last; };

// 0x0000000141472A80
void sub_0000000141472A80(Obj* o, void** p)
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
