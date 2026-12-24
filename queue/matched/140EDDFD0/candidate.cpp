// Empties an array of 0x30-byte elements, destroying each one from the new end onward.
struct Holder_140EDE180
{
    Holder_140EDE180* Reset();   // 0x0000000140EDE180
    char data[0x30];
};


struct Array_140EDDFD0
{
    Holder_140EDE180* pData;               // 0x00
    unsigned int nSize;                     // 0x08

    void Resize(int nNewSize);
};

inline void Array_140EDDFD0::Resize(int nNewSize)
{
    int nDelta = nNewSize - (int)nSize;
    if (nDelta < 0)
    {
        Holder_140EDE180* pElement = pData + nSize + nDelta;
        unsigned long long i = (unsigned int)-nDelta;
        do
        {
            pElement->Reset();
            ++pElement;
        } while (--i != 0);
    }
    nSize = nNewSize;
}

// 0x0000000140EDDFD0
void sub_0000000140EDDFD0(Array_140EDDFD0* pThis)
{
    pThis->Resize(0);
}
