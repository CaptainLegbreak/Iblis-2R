// Appends a reference to the packed list (5 bytes of id, high byte first, then 4 bytes of value). With a seen-set, an
// id is added once, with its value replaced by 0x40000000, and unless the mode is 3 it also goes into the other set.
struct Entry_140B46640
{
    unsigned long long nKey;                // 0x00
};

struct InsertResult_140B5BCF0
{
    Entry_140B46640* pEntry;                // 0x00
    bool bInserted;                         // 0x08
};

static inline unsigned long long Hash_140B46640(unsigned long long k)
{
    k ^= k >> 33;
    k *= 0xFF51AFD7ED558CCDull;
    k ^= k >> 33;
    k *= 0xC4CEB9FE1A85EC53ull;
    k ^= k >> 33;
    return k;
}

struct HashMap_140B5BCF0
{
    unsigned int* pBuckets;                 // 0x00
    Entry_140B46640* pEntries;              // 0x08
    unsigned int* pNext;                    // 0x10
    void* pAllocator;                       // 0x18
    unsigned int nBuckets;                  // 0x20
    unsigned int nCount;                    // 0x24
    unsigned int nCapacity;                 // 0x28

    InsertResult_140B5BCF0* Insert(InsertResult_140B5BCF0* pResult, const unsigned long long& rKey);   // 0x0000000140B5BCF0

    bool Contains(const unsigned long long& rKey) const
    {
        unsigned int nSlot = (unsigned int)Hash_140B46640(rKey) & (nBuckets - 1);
        if (pBuckets)
        {
            for (unsigned int n = pBuckets[nSlot]; n != 0xFFFFFFFF; n = pNext[n])
            {
                if (pEntries[n].nKey == rKey)
                    return true;
            }
        }
        return false;
    }
};

struct Reference_140B65960
{
    unsigned long long nId;                 // 0x00
    unsigned int nValue;                    // 0x08
};

struct Packed_140B65960
{
    unsigned char abId[5];                  // 0x00
    unsigned char abValue[4];               // 0x05
};

struct Writer_140B65960
{
    Packed_140B65960* pData;                // 0x00
    char unk0x08[0x0C - 0x08];
    unsigned int nCount;                    // 0x0C
    HashMap_140B5BCF0* pSeen;               // 0x10
    HashMap_140B5BCF0 tOther;               // 0x18
};

inline void WriteId(Packed_140B65960* pEntry, unsigned long long nId)
{
    pEntry->abId[4] = (unsigned char)nId;
    nId >>= 8;
    pEntry->abId[3] = (unsigned char)nId;
    nId >>= 8;
    pEntry->abId[2] = (unsigned char)nId;
    nId >>= 8;
    pEntry->abId[1] = (unsigned char)nId;
    nId >>= 8;
    pEntry->abId[0] = (unsigned char)nId;
}

// 0x0000000140B65960
bool sub_0000000140B65960(Writer_140B65960* pThis, void* pUnused, const Reference_140B65960* pReference, int nMode)
{
    if (pThis->pSeen)
    {
        unsigned long long nId = pReference->nId >> 30;
        InsertResult_140B5BCF0 tResult;
        if (nMode != 3)
            pThis->tOther.Insert(&tResult, nId);
        if (pThis->pSeen->Contains(nId))
            return true;

        Packed_140B65960* pEntry = &pThis->pData[pThis->nCount++];
        WriteId(pEntry, nId << 30);
        *reinterpret_cast<unsigned int*>(pEntry->abValue) = 0x40000000;
        pThis->pSeen->Insert(&tResult, nId);
        return true;
    }

    Packed_140B65960* pEntry = &pThis->pData[pThis->nCount++];
    WriteId(pEntry, pReference->nId);
    unsigned long long nValue = pReference->nValue;
    pEntry->abValue[0] = (unsigned char)nValue;
    nValue >>= 8;
    pEntry->abValue[1] = (unsigned char)nValue;
    nValue >>= 8;
    pEntry->abValue[2] = (unsigned char)nValue;
    nValue >>= 8;
    pEntry->abValue[3] = (unsigned char)nValue;
    return true;
}
