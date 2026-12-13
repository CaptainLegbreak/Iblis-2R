// Forwards to the worker with a begin and end cursor over the same counter, both taking the count from the second
// argument and starting at position zero.
struct Range_141086FF0
{
    void* pData;    // 0x00
    int nCount;     // 0x08
};

struct Cursor_141086FF0
{
    int* pCounter;  // 0x00
    int nCount;     // 0x08
    int nPos;       // 0x0C
};

struct Tag_141086FF0 {};

void sub_0000000141088230(void* pFirst, Range_141086FF0* pRange, void* pThird, void* pFourth, Cursor_141086FF0* pBegin, Cursor_141086FF0* pEnd, int nFlags, Tag_141086FF0 tTag, void* pContext);   // 0x0000000141088230

// 0x0000000141086FF0
void sub_0000000141086FF0(void* pFirst, Range_141086FF0* pRange, void* pThird, void* pFourth, int nFlags, void* pContext)
{
    int nCounter = 0;
    Cursor_141086FF0 tBegin = { &nCounter, pRange->nCount, 0 };
    Cursor_141086FF0 tEnd = { &nCounter, pRange->nCount, 0 };
    sub_0000000141088230(pFirst, pRange, pThird, pFourth, &tBegin, &tEnd, nFlags, Tag_141086FF0(), pContext);
}
