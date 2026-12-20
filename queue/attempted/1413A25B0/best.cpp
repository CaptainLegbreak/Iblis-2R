struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    String_140035890() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000F) { pData[0] = 0; }
    String_140035890(const String_140035890& tOther);
};

void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

inline String_140035890::String_140035890(const String_140035890& tOther)
{
    sub_000000014005CDA0(this, tOther.pData, tOther.nSize);
}

// One entry's value: an id, a name and two small fields.
struct Info_1413A25B0
{
    int nId;                        // 0x00
    String_140035890 tName;         // 0x08
    int n30 = 0;                    // 0x30
    short n34 = 0;                  // 0x34
};

struct Node_1413A25B0
{
    Node_1413A25B0* pNext;          // 0x00
    Info_1413A25B0 tInfo;           // 0x08
    unsigned int nKind;             // 0x40
};

struct Map_1413A25B0
{
    char pad0[0x138];
    unsigned long long nBuckets;    // 0x138
    Node_1413A25B0** ppBuckets;     // 0x140
    unsigned long long nCount;      // 0x148

    Node_1413A25B0* First() const
    {
        if (!ppBuckets)
            return nullptr;
        Node_1413A25B0** ppEnd = ppBuckets + nBuckets;
        Node_1413A25B0* pNode = *ppBuckets;
        if (!pNode)
        {
            for (Node_1413A25B0** pp = ppBuckets + 1; pp < ppEnd; ++pp)
            {
                pNode = *pp;
                if (pNode)
                    break;
            }
        }
        return pNode;
    }

    Info_1413A25B0 GetOnly() const;
};

// Returns the only entry when there is exactly one and its kind is above 3, else an empty value.
// 0x00000001413A25B0
Info_1413A25B0 Map_1413A25B0::GetOnly() const
{
    if (nCount == 1 && First()->nKind > 3)
        return First()->tInfo;
    return Info_1413A25B0();
}
