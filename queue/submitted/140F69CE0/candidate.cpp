// Appends a 16-byte value to the array, growing it by half plus 8 when full, and returns the new element's index;
// returns the invalid index when growing fails.
extern int g_0000000141D38140;   // 0x0000000141D38140

struct Value_140F69CE0
{
    unsigned long long a[2];
};

struct Index_140F69CE0
{
    int nIndex;

    Index_140F69CE0(int n) : nIndex(n) {}
    Index_140F69CE0(const Index_140F69CE0& o) : nIndex(o.nIndex) {}
};

struct Array_140F69CE0;
bool sub_0000000140816520(Array_140F69CE0* pArray, unsigned int nCapacity);   // 0x0000000140816520
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Array_140F69CE0
{
    Value_140F69CE0* pData;          // 0x00
    unsigned int nCount;             // 0x08
    unsigned int nCapacity;          // 0x0C

    Index_140F69CE0 Add(const Value_140F69CE0& tValue);
};


// 0x0000000140F69CE0
Index_140F69CE0 Array_140F69CE0::Add(const Value_140F69CE0& tValue)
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
                return g_0000000141D38140;
        }
        if (!sub_0000000140816520(this, nNewCapacity))
            return g_0000000141D38140;
    }
    nCount = nNewCount;
    void* pSlot = pData + nIndex;
    if (pSlot)
        *(Value_140F69CE0*)pSlot = tValue;
    return nIndex;
}
