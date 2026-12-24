extern int g_0000000141DCF2D0;   // 0x0000000141DCF2D0
extern int g_0000000141DCF2D8[];   // 0x0000000141DCF2D8
extern int g_00000001418E43E4;   // 0x00000001418E43E4

// Rotates the first entry of the stack to the end, pops it and makes it the current value.
// 0x00000001400600B0
void sub_00000001400600B0()
{
    int* pFirst = g_0000000141DCF2D8;
    int* pMid = g_0000000141DCF2D8 + 1;
    int* pLast = g_0000000141DCF2D8 + g_0000000141DCF2D0;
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
    g_00000001418E43E4 = g_0000000141DCF2D8[--g_0000000141DCF2D0];
}
