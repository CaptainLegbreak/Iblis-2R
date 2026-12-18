// Applies a selection range: orders its two ends (+0x04, +0x08), hands it to 0x1401DD530, then collapses it onto its
// end (+0x00 and +0x04 take +0x08) and clears its flag (+0x0F). An empty range does nothing.

struct sub_00000001401DE5E0_Range
{
    int nCursor;                                     // +0x00
    int nStart;                                      // +0x04
    int nEnd;                                        // +0x08
    char _unk0x0C[0x3];
    bool bFlag;                                      // +0x0F
};

void sub_00000001401DD530(void* pObject, sub_00000001401DE5E0_Range* pRange);   // 0x00000001401DD530

// 0x00000001401DE5E0
void sub_00000001401DE5E0(void* pObject, sub_00000001401DE5E0_Range* pRange)
{
    const int nStart = pRange->nStart;
    const int nEnd = pRange->nEnd;
    if (nStart != nEnd)
    {
        if (nStart > nEnd)
        {
            pRange->nEnd = nStart;
            pRange->nStart = nEnd;
        }

        sub_00000001401DD530(pObject, pRange);
        pRange->nCursor = pRange->nEnd;
        pRange->nStart = pRange->nEnd;
        pRange->bFlag = false;
    }
}
