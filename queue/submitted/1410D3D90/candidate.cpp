// iblis: fp:fast
// 0x00000001410D3D90
int sub_00000001410D3D90(void* unused, const float* v)
{
    unsigned int i = v[0] < v[1] ? 1 : 0;
    if (v[i] < v[2])
        i = 2;
    return i;
}
