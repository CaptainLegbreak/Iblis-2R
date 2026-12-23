void sub_00000001410E6C60(unsigned char* pData, unsigned int nWidth, unsigned int nStride, unsigned int nRows);   // 0x00000001410E6C60
void Signed_1410E6C60(unsigned char* pData, unsigned int nWidth, unsigned int nStride, unsigned int nRows);   // 0x00000001410E6C60
// iblis: differs the same for signed values: the original calls it from a case of its own, and the link kept one copy of the two equal bodies
void sub_00000001410E6D80(unsigned char* pData, unsigned int nWidth, unsigned int nStride, unsigned int nRows);   // 0x00000001410E6D80
void Signed_1410E6D80(unsigned char* pData, unsigned int nWidth, unsigned int nStride, unsigned int nRows);   // 0x00000001410E6D80
// iblis: differs the same for signed values: the original calls it from a case of its own, and the link kept one copy of the two equal bodies
void sub_00000001410E6EA0(unsigned char* pData, unsigned int nWidth, unsigned int nStride, unsigned int nRows);   // 0x00000001410E6EA0
void Signed_1410E6EA0(unsigned char* pData, unsigned int nWidth, unsigned int nStride, unsigned int nRows);   // 0x00000001410E6EA0
// iblis: differs the same for signed values: the original calls it from a case of its own, and the link kept one copy of the two equal bodies
void sub_00000001410E6FC0(float* pData, unsigned int nWidth, unsigned int nStride, unsigned int nRows);   // 0x00000001410E6FC0

// A column's type: the lowest two bits are the number of components less one, the next three their kind.
struct Type_1410E6B10
{
    unsigned int nCode;
};
struct Column_1410E6B10
{
    unsigned int nOffset;                   // 0x00
    unsigned int nStride;                   // 0x04
};
struct Layout_10CC2F0;
Column_1410E6B10* sub_00000001410CC2F0(const Layout_10CC2F0* self, Column_1410E6B10* out, unsigned int index);   // 0x00000001410CC2F0

// The columns' types, in place or on the heap (then the first number is negative).
struct Layout_1410E6B10
{
    int nHead;                              // 0x00
    unsigned int n04;                       // 0x04
    union                                   // 0x08
    {
        Type_1410E6B10* pTypes;
        unsigned char aOwn[0x20];
    };
    unsigned int n28;                       // 0x28
    unsigned int nRows;                     // 0x2C

    unsigned int Count() const { return nHead & 0x7FFFFFFF; }
    __forceinline const Type_1410E6B10& operator[](unsigned int i) const
    {
        return (nHead < 0 ? pTypes : reinterpret_cast<const Type_1410E6B10*>(((unsigned long long)aOwn + 3) & ~3ull))[i];
    }
};
// A vertex table: its data (the low four bits are flags) and its columns.
struct Table_1410E6B10
{
    unsigned long long nData;               // 0x00
    Layout_1410E6B10 tLayout;               // 0x08
};

inline int Kind_1410E6B10(unsigned int nType) { return (nType >> 2) & 7; }
inline unsigned int Components_1410E6B10(unsigned int nType) { return (nType & 3) + 1; }

// Undoes the vertical delta filter of every column of a vertex table.
// 0x00000001410E6B10
void sub_00000001410E6B10(Table_1410E6B10* pTable)
{
    const Layout_1410E6B10& tLayout = pTable->tLayout;
    for (unsigned int i = 0; i < tLayout.Count(); ++i)
    {
        const Type_1410E6B10 tType = tLayout[i];
        const unsigned int nRows = tLayout.nRows;
        unsigned int nStride = 0;
        unsigned char* pData;
        if (nRows)
        {
            Column_1410E6B10 tColumn;
            sub_00000001410CC2F0(reinterpret_cast<const Layout_10CC2F0*>(&tLayout), &tColumn, i);
            pData = reinterpret_cast<unsigned char*>((pTable->nData & ~15ull) + tColumn.nOffset);
            nStride = tColumn.nStride;
        }
        else
            pData = nullptr;
        switch (Kind_1410E6B10(tType.nCode))
        {
        case 0:
            sub_00000001410E6C60(pData, Components_1410E6B10(tType.nCode), nStride, nRows);
            break;
        case 1:
            Signed_1410E6C60(pData, Components_1410E6B10(tType.nCode), nStride, nRows);
            break;
        case 2:
            sub_00000001410E6D80(pData, Components_1410E6B10(tType.nCode), nStride, nRows);
            break;
        case 3:
            Signed_1410E6D80(pData, Components_1410E6B10(tType.nCode), nStride, nRows);
            break;
        case 4:
            sub_00000001410E6EA0(pData, Components_1410E6B10(tType.nCode), nStride, nRows);
            break;
        case 5:
            Signed_1410E6EA0(pData, Components_1410E6B10(tType.nCode), nStride, nRows);
            break;
        case 7:
            sub_00000001410E6FC0((float*)pData, Components_1410E6B10(tType.nCode), nStride, nRows);
            break;
        }
    }
}
