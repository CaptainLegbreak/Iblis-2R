// Empties an array of 0x30-byte elements, destroying each one from the new end onward.
struct Element_140F62300
{
    char data[0x30];
};

void sub_0000000140F624B0(Element_140F62300* pElement);   // 0x0000000140F624B0

struct Array_140F62300
{
    Element_140F62300* pData;               // 0x00
    unsigned int nSize;                     // 0x08

    void Resize(int nNewSize);
};

inline void Array_140F62300::Resize(int nNewSize)
{
    int nDelta = nNewSize - (int)nSize;
    if (nDelta < 0)
    {
        Element_140F62300* pElement = pData + nSize + nDelta;
        unsigned long long i = (unsigned int)-nDelta;
        do
        {
            sub_0000000140F624B0(pElement);
            ++pElement;
        } while (--i != 0);
    }
    nSize = nNewSize;
}

// 0x0000000140F62300
void sub_0000000140F62300(Array_140F62300* pThis)
{
    pThis->Resize(0);
}
