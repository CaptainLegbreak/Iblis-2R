struct String { char buf[16]; unsigned long long size; unsigned long long capacity; };
void sub_00000001407C3660(String* s);   // 0x00000001407C3660
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x0000000140BC12B0
String* sub_0000000140BC12B0(String* s)
{
    s->size = 0;
    s->capacity = 15;
    s->buf[0] = 0;
    sub_00000001407C3660(s);
    return s;
}
