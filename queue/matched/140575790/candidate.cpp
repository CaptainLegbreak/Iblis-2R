// 0x0000000140575790  removes an element by copying the last one into its place and dropping the last
struct Element_140575790
{
    unsigned long long a[20];
};

struct Array_140575790
{
    char pad00[0x38];
    Element_140575790* pBegin;      // 0x38
    Element_140575790* pEnd;        // 0x40
};

// 0x0000000140575790
void sub_0000000140575790(Array_140575790* pArray, unsigned long long nIndex)
{
    Element_140575790 tLast = pArray->pEnd[-1];
    pArray->pBegin[nIndex] = tLast;
    --pArray->pEnd;
}
