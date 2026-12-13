// Computes the serialized size: one tag byte and the size of each repeated item, plus the unknown fields; caches it.
struct Item_1411BB7F0;
int sub_00000001411C2890(Item_1411BB7F0* pItem);   // 0x00000001411C2890
struct Unknown_1411BB7F0 { void* pData; unsigned long long nSize; };
struct UnknownHolder_1411BB7F0 { Unknown_1411BB7F0* pFields; };
int sub_0000000140A6CFB0(UnknownHolder_1411BB7F0* pHolder);   // 0x0000000140A6CFB0
struct Message_1411BB7F0 { void* pVtbl; UnknownHolder_1411BB7F0 unknown; unsigned int aHasBits[1]; int nCachedSize; Item_1411BB7F0** ppItems; int nItems; };
// 0x00000001411BB7F0
int sub_00000001411BB7F0(Message_1411BB7F0* pThis)
{
    int nTotal = pThis->nItems;
    for (int i = 0; i < pThis->nItems; ++i) nTotal += sub_00000001411C2890(pThis->ppItems[i]);
    if (pThis->unknown.pFields && pThis->unknown.pFields->nSize) nTotal += sub_0000000140A6CFB0(&pThis->unknown);
    pThis->nCachedSize = nTotal;
    return nTotal;
}
