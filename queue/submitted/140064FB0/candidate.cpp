extern int g_0000000141EBE5A8;   // 0x0000000141EBE5A8
extern int g_0000000141EBE5B0[];   // 0x0000000141EBE5B0
extern int g_00000001419D33C4;   // 0x00000001419D33C4

// Rotates the first entry of the stack to the end, pops it and makes it the current value.
// 0x0000000140064FB0
void sub_0000000140064FB0()
{
    int* pFirst = g_0000000141EBE5B0;
    int* pMid = g_0000000141EBE5B0 + 1;
    int* pLast = g_0000000141EBE5B0 + g_0000000141EBE5A8;
    if (pMid != pLast)
    {
        for (int* pNext = pMid; ; )
        {
            int nValue = *pFirst;
            *pFirst = *pNext;
            *pNext = nValue;
            ++pFirst;
            ++pNext;
            if (pFirst == pMid)
            {
                if (pNext == pLast)
                    break;
                pMid = pNext;
            }
            else if (pNext == pLast)
            {
                pNext = pMid;
            }
        }
    }
    g_00000001419D33C4 = g_0000000141EBE5B0[--g_0000000141EBE5A8];
}
