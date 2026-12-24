struct String { char buf[16]; unsigned long long size; unsigned long long capacity; };
void sub_0000000140752A90(String* s);   // 0x0000000140752A90
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x0000000140B46F70
String* sub_0000000140B46F70(String* s)
{
    s->size = 0;
    s->capacity = 15;
    s->buf[0] = 0;
    sub_0000000140752A90(s);
    return s;
}
