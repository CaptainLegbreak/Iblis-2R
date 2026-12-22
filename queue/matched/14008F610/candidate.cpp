struct IPayload_14008F8C0
{
    virtual void Destroy(int nFlags);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

// A callback slot (bit 0 set: heap pointer; clear: the object lives in the slot) and the key it was registered under.
struct Entry_14008F610
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08
    void* pKey;                             // 0x28

    IPayload_14008F8C0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14008F8C0*)(nValue & ~1ull) : (IPayload_14008F8C0*)this;
    }

    void Reset()
    {
        IPayload_14008F8C0* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct EntryArray_14008F610
{
    Entry_14008F610* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
};

// Removes the entry registered under pKey: the last entry moves into its place and the array shrinks by one.
// 0x14008F610
void sub_000000014008F610(EntryArray_14008F610* pArray, void* pKey)
{
    Entry_14008F610* pEntry = pArray->pData;
    Entry_14008F610* pEnd = pEntry + pArray->nCount;
    for (; pEntry != pEnd; ++pEntry)
    {
        if (pKey == pEntry->pKey)
        {
            Entry_14008F610* pLast = pEnd - 1;
            if (pEntry != pLast)
            {
                pEntry->Reset();
                sub_000000014008F8C0(&pEntry->nValue, &pLast->nValue);
                pEntry->pKey = pLast->pKey;
            }
            --pArray->nCount;
            pLast->Reset();
            return;
        }
    }
}
