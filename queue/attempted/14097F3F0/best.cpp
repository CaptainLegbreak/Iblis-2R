struct Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Record_14097F3F0
{
    char pad00[0x18];
    unsigned int nNext;                     // 0x18: offset to the next record
};

struct Blob_14097F3F0
{
    char pad00[0x14];
    unsigned int nFirst;                    // 0x14: offset of the first record
    unsigned int nEnd;                      // 0x18: offset past the last record
};

struct Visitor_14097F3F0
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Visit(Record_14097F3F0** ppRecord);
};

// A callable passed by value, kept inline or, with the low bit set, as a pointer to a heap object.
struct Callback_14097F3F0
{
    union
    {
        unsigned char aInline[0x28];
        unsigned long long nTaggedObject;
        unsigned char bOnHeap : 1;
    };

    __forceinline Visitor_14097F3F0* GetObject()
    {
        Visitor_14097F3F0* pObject = reinterpret_cast<Visitor_14097F3F0*>(this);
        if (bOnHeap)
            pObject = reinterpret_cast<Visitor_14097F3F0*>(nTaggedObject & ~1ull);
        return pObject;
    }

    __forceinline ~Callback_14097F3F0()
    {
        if (Visitor_14097F3F0* pObject = GetObject())
        {
            pObject->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct Records_14097F3F0
{
    Blob_14097F3F0* pBlob;                  // 0x00

    __forceinline Record_14097F3F0* First() const
    {
        if (pBlob->nEnd == pBlob->nFirst)
            return nullptr;
        return reinterpret_cast<Record_14097F3F0*>(reinterpret_cast<char*>(pBlob) + pBlob->nFirst);
    }

    __forceinline Record_14097F3F0* Next(Record_14097F3F0* pRecord) const
    {
        Record_14097F3F0* pNext = reinterpret_cast<Record_14097F3F0*>(reinterpret_cast<char*>(pRecord) + pRecord->nNext);
        if (pNext == reinterpret_cast<Record_14097F3F0*>(reinterpret_cast<char*>(pBlob) + pBlob->nEnd))
            return nullptr;
        return pNext;
    }

    void ForEach(Callback_14097F3F0 tCallback);
};

// Calls the callback for every record in the blob.
// 0x000000014097F3F0
void Records_14097F3F0::ForEach(Callback_14097F3F0 tCallback)
{
    for (Record_14097F3F0* pRecord = First(); pRecord; pRecord = Next(pRecord))
    {
        Record_14097F3F0* pArgument = pRecord;
        tCallback.GetObject()->Visit(&pArgument);
    }
}
