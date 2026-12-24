// 0x0000000140506D80  removes an element by copying the last one into its place and dropping the last
struct Element_140506D80
{
    unsigned long long a[20];
};

struct Array_140506D80
{
    char pad00[0x38];
    Element_140506D80* pBegin;      // 0x38
    Element_140506D80* pEnd;        // 0x40
};

// 0x0000000140506D80
void sub_0000000140506D80(Array_140506D80* pArray, unsigned long long nIndex)
{
    Element_140506D80 tLast = pArray->pEnd[-1];
    pArray->pBegin[nIndex] = tLast;
    --pArray->pEnd;
}
