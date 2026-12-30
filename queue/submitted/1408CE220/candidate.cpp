struct Elem_1408CE220
{
    virtual ~Elem_1408CE220();
    char data[0x60];
};

struct Array_1408CE220
{
    Elem_1408CE220* pData;                  // 0x00
    unsigned int nCount;                    // 0x08

    void SetCount(unsigned int nNewCount)
    {
        unsigned int nOldCount = nCount;
        Elem_1408CE220* pFirst = pData;
        unsigned long long nEnd = nOldCount;
        for (long long i = (int)(nNewCount - nOldCount); i < 0; ++i)
            pFirst[nEnd + i].~Elem_1408CE220();
        nCount = nNewCount;
    }
};

// Destroys every element of the array and empties it.
// 0x00000001408CE220
void sub_00000001408CE220(Array_1408CE220* pArray)
{
    pArray->SetCount(0);
}
