struct Arr { char pad[0x10]; int count; int pad2; int* data; };

// 0x0000000140AEDFD0
int sub_0000000140AEDFD0(const Arr* a)
{
    int h = a->count;
    for (int i = 0; i < a->count; ++i)
        h = h * 1000003 + a->data[i];
    return h;
}
