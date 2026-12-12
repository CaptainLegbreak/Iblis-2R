#pragma pack(push, 1)
struct S17 { void* a; void* b; unsigned char c; };
#pragma pack(pop)
void sub_000000014019BBF0(S17* s);   // 0x000000014019BBF0

// 0x00000001400FF9E0
void sub_00000001400FF9E0(const S17* s)
{
    S17 t = *s;
    sub_000000014019BBF0(&t);
}
