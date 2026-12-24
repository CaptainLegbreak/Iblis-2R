void* sub_000000014074AB20(void** pValue, void* p);   // 0x000000014074AB20

struct sub_000000014074C4A0Strc
{
    void* p0;
    void* p8;
};

// 0x000000014074C4A0
void* sub_000000014074C4A0(sub_000000014074C4A0Strc* p, void** pp)
{
    void* pValue = p->p8;
    return sub_000000014074AB20(&pValue, *pp);
}
