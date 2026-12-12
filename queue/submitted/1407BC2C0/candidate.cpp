void* sub_00000001407BA7D0(void** pValue, void* p);   // 0x00000001407BA7D0

struct sub_00000001407BC2C0Strc
{
    void* p0;
    void* p8;
};

// 0x00000001407BC2C0
void* sub_00000001407BC2C0(sub_00000001407BC2C0Strc* p, void** pp)
{
    void* pValue = p->p8;
    return sub_00000001407BA7D0(&pValue, *pp);
}
