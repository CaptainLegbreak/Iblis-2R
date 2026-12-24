// iblis: fp:fast
struct Part_140FB45A0
{
    float x, y;
    Part_140FB45A0();   // 0x00000001402DCFB0
};

struct Entry_140FB45A0
{
    Part_140FB45A0 aParts[4];
};

// 0x0000000140FB45A0
void sub_0000000140FB45A0(Entry_140FB45A0* pFirst, Entry_140FB45A0* pLast)
{
    for (Entry_140FB45A0* pBack = pLast - 1; pBack > pFirst; --pBack)
    {
        Entry_140FB45A0* pMax = pBack;
        for (Entry_140FB45A0* p = pBack; p > pFirst; )
        {
            --p;
            if (pMax->aParts[0].x <= p->aParts[0].x)
                pMax = p;
        }
        if (pMax != pBack)
        {
            Entry_140FB45A0 tTemp;
            *(unsigned long long*)&tTemp.aParts[0] = *(unsigned long long*)&pMax->aParts[0];
            *(unsigned long long*)&pMax->aParts[0] = *(unsigned long long*)&pBack->aParts[0];
            *(unsigned long long*)&pBack->aParts[0] = *(unsigned long long*)&tTemp.aParts[0];
        }
    }
}
