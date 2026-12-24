struct Obj { char pad[0x30]; const void* data; unsigned long long size; };
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

// 0x00000001412D98C0
void* sub_00000001412D98C0(Obj* o, void* out)
{
    sub_000000014005CDB0((String_1400357E0*)out, (const char*)o->data, o->size);
    return out;
}
