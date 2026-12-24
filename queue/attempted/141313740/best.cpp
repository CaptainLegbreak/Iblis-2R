struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    String_1400357E0() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000F) { pData[0] = 0; }
    String_1400357E0(const String_1400357E0& tOther);
};

void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

inline String_1400357E0::String_1400357E0(const String_1400357E0& tOther)
{
    sub_000000014005CDB0(this, tOther.pData, tOther.nSize);
}

// One entry's value: an id, a name and two small fields.
struct Info_141313740
{
    int nId;                        // 0x00
    String_1400357E0 tName;         // 0x08
    int n30 = 0;                    // 0x30
    short n34 = 0;                  // 0x34
};

struct Node_141313740
{
    Node_141313740* pNext;          // 0x00
    Info_141313740 tInfo;           // 0x08
    unsigned int nKind;             // 0x40
};

struct Map_141313740
{
    char pad0[0x138];
    unsigned long long nBuckets;    // 0x138
    Node_141313740** ppBuckets;     // 0x140
    unsigned long long nCount;      // 0x148

    Node_141313740* First() const
    {
        if (!ppBuckets)
            return nullptr;
        Node_141313740** ppEnd = ppBuckets + nBuckets;
        Node_141313740* pNode = *ppBuckets;
        if (!pNode)
        {
            for (Node_141313740** pp = ppBuckets + 1; pp < ppEnd; ++pp)
            {
                pNode = *pp;
                if (pNode)
                    break;
            }
        }
        return pNode;
    }

    Info_141313740 GetOnly() const;
};

// Returns the only entry when there is exactly one and its kind is above 3, else an empty value.
// 0x0000000141313740
Info_141313740 Map_141313740::GetOnly() const
{
    if (nCount == 1 && First()->nKind > 3)
        return First()->tInfo;
    return Info_141313740();
}
