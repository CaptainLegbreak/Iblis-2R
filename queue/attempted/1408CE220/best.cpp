struct sub_000000014093FA90Elem
{
    virtual ~sub_000000014093FA90Elem();
    char data[0x60];
};

struct sub_000000014093FA90Array
{
    sub_000000014093FA90Elem* pData;
    int nCount;

    __forceinline void SetCount(int nNewCount)
    {
        int nDelta = nNewCount - nCount;
        if (nDelta < 0)
        {
            sub_000000014093FA90Elem* pElem = pData + (nCount + (long long)nDelta);
            for (long long n = -(long long)nDelta; n; --n, ++pElem)
                pElem->~sub_000000014093FA90Elem();
        }
        nCount = nNewCount;
    }
};

// 0x00000001408CE220
void sub_00000001408CE220(sub_000000014093FA90Array* p)
{
    p->SetCount(0);
}
