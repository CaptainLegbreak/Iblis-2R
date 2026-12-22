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

inline void Remove_1405EB7E0(EntryArray_14008F610* pArray, void* pKey)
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
void sub_000000014008F610(EntryArray_14008F610* pArray, void* pKey);   // 0x000000014008F610

struct World_1405EB7E0
{
    char pad000[0x128];
    EntryArray_14008F610 t128;              // 0x128
    char pad138[0x2C8 - 0x138];
    EntryArray_14008F610 t2C8;              // 0x2C8
};
struct Registry_14028B4C0;
Registry_14028B4C0* sub_000000014028B4C0();   // 0x000000014028B4C0
struct Thing_14091C340;
void sub_000000014091C340(Thing_14091C340* p);   // 0x000000014091C340
// iblis: differs this caller passes the object at +0x128 in rcx (mov rcx,[rsi+0x128] before the call), which the callee releases

struct Owner_1405EB7E0
{
    char pad000[0x128];
    Thing_14091C340* p128;                  // 0x128
    char pad130[8];
    void* p138;                             // 0x138
    void* p140;                             // 0x140
};

// 0x00000001405EB7E0
void sub_00000001405EB7E0(Owner_1405EB7E0* pOwner)
{
    if (pOwner->p138)
    {
        World_1405EB7E0* pWorld = (World_1405EB7E0*)sub_000000014028B4C0();
        Remove_1405EB7E0(&pWorld->t2C8, pOwner->p138);
    }
    if (pOwner->p140)
    {
        World_1405EB7E0* pWorld = (World_1405EB7E0*)sub_000000014028B4C0();
        sub_000000014008F610(&pWorld->t128, pOwner->p140);
    }
    if (pOwner->p128)
        sub_000000014091C340(pOwner->p128);
    pOwner->p128 = 0;
}
