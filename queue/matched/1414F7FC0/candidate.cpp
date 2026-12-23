struct Obj { char pad[0x30]; const void* data; unsigned long long size; };
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

// 0x00000001414F7FC0
void* sub_00000001414F7FC0(Obj* o, void* out)
{
    sub_000000014005CDA0((String_140035890*)out, (const char*)o->data, o->size);
    return out;
}
