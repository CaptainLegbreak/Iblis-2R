struct IPayload_14007FF80
{
    virtual void Destroy(int nFlags);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

// A callback slot (bit 0 set: heap pointer; clear: the object lives in the slot) and the key it was registered under.
struct Entry_14007FCD0
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08
    void* pKey;                             // 0x28

    IPayload_14007FF80* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14007FF80*)(nValue & ~1ull) : (IPayload_14007FF80*)this;
    }

    void Reset()
    {
        IPayload_14007FF80* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct EntryArray_14007FCD0
{
    Entry_14007FCD0* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
};

// Removes the entry registered under pKey: the last entry moves into its place and the array shrinks by one.
// 0x14007FCD0
void sub_000000014007FCD0(EntryArray_14007FCD0* pArray, void* pKey)
{
    Entry_14007FCD0* pEntry = pArray->pData;
    Entry_14007FCD0* pEnd = pEntry + pArray->nCount;
    for (; pEntry != pEnd; ++pEntry)
    {
        if (pKey == pEntry->pKey)
        {
            Entry_14007FCD0* pLast = pEnd - 1;
            if (pEntry != pLast)
            {
                pEntry->Reset();
                sub_000000014007FF80(&pEntry->nValue, &pLast->nValue);
                pEntry->pKey = pLast->pKey;
            }
            --pArray->nCount;
            pLast->Reset();
            return;
        }
    }
}
