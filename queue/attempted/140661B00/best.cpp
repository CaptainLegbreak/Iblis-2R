struct sub_0000000140661B00_Ring { unsigned long long nHead; };
struct sub_0000000140661B00_It { sub_0000000140661B00_Ring* pRing; unsigned long long nPos; };
void sub_0000000140662210(sub_0000000140661B00_Ring* pThis, sub_0000000140661B00_It* pOut, sub_0000000140661B00_It* pBegin, sub_0000000140661B00_It* pEnd);   // 0x0000000140662210

// 0x0000000140661B00
void sub_0000000140661B00(sub_0000000140661B00_Ring* pThis)
{
    sub_0000000140661B00_It out;
    sub_0000000140661B00_It tmp = { pThis, (pThis->nHead + 20) % 19 };
    sub_0000000140661B00_It end = tmp;
    sub_0000000140661B00_It begin = { pThis, pThis->nHead };
    sub_0000000140662210(pThis, &out, &begin, &end);
}
