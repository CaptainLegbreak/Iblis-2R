struct sub_00000001413A7080Strc
{
    char pad0[0x14];
    int n14;
    void* p18;
};

void sub_00000001413A4870(void* p);   // 0x00000001413A4870

// 0x00000001413A7080
int sub_00000001413A7080(sub_00000001413A7080Strc* p)
{
    if (p->n14 >= 0)
        sub_00000001413A4870(p->p18);
    return 0;
}
