void sub_0000000140378920(void* a, void* b, int n);   // 0x0000000140378920
struct Arg { void* a; void* b; };

// 0x00000001403E3F80
int sub_00000001403E3F80(void* p, Arg* arg)
{
    sub_0000000140378920(p, arg->b, 6);
    return 1;
}
