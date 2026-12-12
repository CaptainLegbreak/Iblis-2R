struct G { char pad[0x673C]; int n; };
G* sub_000000014085BA30();   // 0x000000014085BA30
// iblis: differs 0x140648E30 declares it void() because it ignores the result; it returns the object whose field this sets

// 0x00000001400A7AC0
void sub_00000001400A7AC0(void* unused, int* p)
{
    int n = *p + 2;
    sub_000000014085BA30()->n = n;
}
