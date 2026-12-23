struct Obj { char pad[0x30]; const void* data; unsigned long long size; };
void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0

// 0x00000001414F7FC0
void* sub_00000001414F7FC0(Obj* o, void* out)
{
    sub_000000014005CDA0(out, o->data, o->size);
    return out;
}
