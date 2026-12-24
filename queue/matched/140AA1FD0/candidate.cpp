class Array
{
public:
    virtual void Destroy(int bFree);
    Array* pNext;
    unsigned nRefs;
};

// 0x0000000140AA1FD0
void sub_0000000140AA1FD0(Array* p)
{
    for (;;)
    {
        Array* pNext = p->pNext;
        if (--p->nRefs == 0)
            p->Destroy(1);
        if (!pNext)
            break;
        p = pNext;
    }
}
