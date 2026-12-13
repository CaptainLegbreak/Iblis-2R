// A small value: a payload pointer, an 8-bit type tag and an ownership flag in the same word.
struct Value_141536AE0
{
    void* pPayload;                         // 0x00
    int nType : 8;                          // 0x08
    unsigned int bFlag : 1;                 // 0x08 bit 8
    void* pExtra;                           // 0x10

    void Swap(Value_141536AE0& tOther)
    {
        int nOldType = nType;
        nType = tOther.nType;
        tOther.nType = nOldType;

        void* pOldPayload = pPayload;
        pPayload = tOther.pPayload;
        tOther.pPayload = pOldPayload;

        unsigned int bOldFlag = bFlag;
        bFlag = tOther.bFlag;
        tOther.bFlag = bOldFlag;
    }
};

void sub_0000000141536730(void* pResult, void* pValue);   // 0x0000000141536730
void sub_00000001415369E0(Value_141536AE0* pValue);   // 0x00000001415369E0

// Copy assignment by copy and swap: copies pSource into a temporary, swaps it with this value and destroys the old
// contents with the temporary.
// 0x0000000141536AE0
Value_141536AE0* sub_0000000141536AE0(Value_141536AE0* pThis, void* pSource)
{
    Value_141536AE0 tCopy;
    sub_0000000141536730(&tCopy, pSource);

    pThis->Swap(tCopy);

    sub_00000001415369E0(&tCopy);
    return pThis;
}
