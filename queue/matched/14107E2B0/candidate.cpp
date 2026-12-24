struct sub_000000014107E2B0Strc;
typedef void (*sub_0000000141102670Fn)(void* pContext, void* pData);

struct sub_000000014107E2B0Strc
{
    void* p0;
    sub_0000000141102670Fn pfn8;
    char aData10[0x28];
    void* pContext38;
};

// 0x000000014107E2B0
void sub_000000014107E2B0(sub_000000014107E2B0Strc* p)
{
    p->pfn8(p->pContext38, p->aData10);
}
