struct sub_0000000140A6C850Strc
{
    void* p0;
    void* p8;
};

void* sub_0000000140A6CAA0(void* a, void* b);   // 0x0000000140A6CAA0

// 0x0000000140A6C850
void* sub_0000000140A6C850(sub_0000000140A6C850Strc* p, void* a)
{
    return sub_0000000140A6CAA0(a, p->p8);
}
