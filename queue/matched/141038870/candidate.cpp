// iblis: fp:fast
struct Part_141038870
{
    float x, y;
    Part_141038870();   // 0x00000001403264A0
};

struct Entry_141038870
{
    Part_141038870 aParts[4];
};

// 0x0000000141038870
void sub_0000000141038870(Entry_141038870* pFirst, Entry_141038870* pLast)
{
    for (Entry_141038870* pBack = pLast - 1; pBack > pFirst; --pBack)
    {
        Entry_141038870* pMax = pBack;
        for (Entry_141038870* p = pBack; p > pFirst; )
        {
            --p;
            if (pMax->aParts[0].x <= p->aParts[0].x)
                pMax = p;
        }
        if (pMax != pBack)
        {
            Entry_141038870 tTemp;
            *(unsigned long long*)&tTemp.aParts[0] = *(unsigned long long*)&pMax->aParts[0];
            *(unsigned long long*)&pMax->aParts[0] = *(unsigned long long*)&pBack->aParts[0];
            *(unsigned long long*)&pBack->aParts[0] = *(unsigned long long*)&tTemp.aParts[0];
        }
    }
}
