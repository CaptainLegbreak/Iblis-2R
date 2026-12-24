struct Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Record_14090C850
{
    char pad00[0x18];
    unsigned int nNext;                     // 0x18: offset to the next record
};

struct Blob_14090C850
{
    char pad00[0x14];
    unsigned int nFirst;                    // 0x14: offset of the first record
    unsigned int nEnd;                      // 0x18: offset past the last record
};

struct Visitor_14090C850
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Visit(Record_14090C850** ppRecord);
};

// A callable passed by value, kept inline or, with the low bit set, as a pointer to a heap object.
struct Callback_14090C850
{
    union
    {
        unsigned char aInline[0x28];
        unsigned long long nTaggedObject;
        unsigned char bOnHeap : 1;
    };

    __forceinline Visitor_14090C850* GetObject()
    {
        Visitor_14090C850* pObject = reinterpret_cast<Visitor_14090C850*>(this);
        if (bOnHeap)
            pObject = reinterpret_cast<Visitor_14090C850*>(nTaggedObject & ~1ull);
        return pObject;
    }

    __forceinline ~Callback_14090C850()
    {
        if (Visitor_14090C850* pObject = GetObject())
        {
            pObject->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct Records_14090C850
{
    Blob_14090C850* pBlob;                  // 0x00

    __forceinline Record_14090C850* First() const
    {
        if (pBlob->nEnd == pBlob->nFirst)
            return nullptr;
        return reinterpret_cast<Record_14090C850*>(reinterpret_cast<char*>(pBlob) + pBlob->nFirst);
    }

    __forceinline Record_14090C850* Next(Record_14090C850* pRecord) const
    {
        Record_14090C850* pNext = reinterpret_cast<Record_14090C850*>(reinterpret_cast<char*>(pRecord) + pRecord->nNext);
        if (pNext == reinterpret_cast<Record_14090C850*>(reinterpret_cast<char*>(pBlob) + pBlob->nEnd))
            return nullptr;
        return pNext;
    }

    void ForEach(Callback_14090C850 tCallback);
};

// Calls the callback for every record in the blob.
// 0x000000014090C850
void Records_14090C850::ForEach(Callback_14090C850 tCallback)
{
    for (Record_14090C850* pRecord = First(); pRecord; pRecord = Next(pRecord))
    {
        Record_14090C850* pArgument = pRecord;
        tCallback.GetObject()->Visit(&pArgument);
    }
}
