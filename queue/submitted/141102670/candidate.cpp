struct sub_0000000141102670Strc;
typedef void (*sub_0000000141102670Fn)(void* pContext, void* pData);

struct sub_0000000141102670Strc
{
    void* p0;
    sub_0000000141102670Fn pfn8;
    char aData10[0x28];
    void* pContext38;
};

// 0x0000000141102670
void sub_0000000141102670(sub_0000000141102670Strc* p)
{
    p->pfn8(p->pContext38, p->aData10);
}
