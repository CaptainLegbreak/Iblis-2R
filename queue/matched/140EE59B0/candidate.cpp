// Appends a 16-byte value to the array, growing it by half plus 8 when full, and returns the new element's index;
// returns the invalid index when growing fails.
extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Value_140EE59B0
{
    unsigned long long a[2];
};

struct Index_140EE59B0
{
    int nIndex;

    Index_140EE59B0(int n) : nIndex(n) {}
    Index_140EE59B0(const Index_140EE59B0& o) : nIndex(o.nIndex) {}
};

struct Array_140EE59B0;
bool sub_00000001407A5400(Array_140EE59B0* pArray, unsigned int nCapacity);   // 0x00000001407A5400
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Array_140EE59B0
{
    Value_140EE59B0* pData;          // 0x00
    unsigned int nCount;             // 0x08
    unsigned int nCapacity;          // 0x0C

    Index_140EE59B0 Add(const Value_140EE59B0& tValue);
};


// 0x0000000140EE59B0
Index_140EE59B0 Array_140EE59B0::Add(const Value_140EE59B0& tValue)
{
    unsigned int nIndex = nCount;
    unsigned int nNewCount = nIndex + 1;
    if (nIndex >= nCapacity)
    {
        unsigned int nNewCapacity;
        if (!nNewCount)
            nNewCapacity = nNewCount + 8;
        else
        {
            nNewCapacity = nNewCount + 8 + (nNewCount >> 1);
            if (nNewCapacity < nNewCount)
                return g_0000000141C48F60;
        }
        if (!sub_00000001407A5400(this, nNewCapacity))
            return g_0000000141C48F60;
    }
    nCount = nNewCount;
    void* pSlot = pData + nIndex;
    if (pSlot)
        *(Value_140EE59B0*)pSlot = tValue;
    return nIndex;
}
