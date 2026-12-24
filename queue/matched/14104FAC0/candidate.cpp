// iblis: fp:fast
// 0x000000014104FAC0
int sub_000000014104FAC0(void* unused, const float* v)
{
    unsigned int i = v[0] < v[1] ? 1 : 0;
    if (v[i] < v[2])
        i = 2;
    return i;
}
