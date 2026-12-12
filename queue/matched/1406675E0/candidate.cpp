struct Obj { char pad[0x58]; void** arr; unsigned __int64 count; };

// 0x00000001406675E0
void* sub_00000001406675E0(Obj* o, int i)
{
    if (i >= 0 && (unsigned int)i < o->count)
        return o->arr[i];
    return 0;
}
