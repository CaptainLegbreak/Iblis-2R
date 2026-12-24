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
template <class F> __forceinline Entry_14008F610* FindIf_140529F50(Entry_14008F610* pEntry, Entry_14008F610* pEnd, F f)
{
    for (; pEntry != pEnd; ++pEntry)
        if (f(*pEntry))
            break;
    return pEntry;
}
__forceinline void Remove_140529F50(EntryArray_14008F610* pArray, void* const& pKey)
{
    Entry_14008F610* pEnd = pArray->pData + pArray->nCount;
    Entry_14008F610* pEntry = FindIf_140529F50(pArray->pData, pEnd, [&pKey](const Entry_14008F610& t) { return pKey == t.pKey; });
    if (pEntry == pEnd)
        return;
    Entry_14008F610* pLast = pEnd - 1;
    if (pEntry != pLast)
    {
        pEntry->Reset();
        sub_000000014008F8C0(&pEntry->nValue, &pLast->nValue);
        pEntry->pKey = pLast->pKey;
    }
    --pArray->nCount;
    pLast->Reset();
}
__forceinline void RemoveV(EntryArray_14008F610* pArray, void* pKey)
{
    Entry_14008F610* pEnd = pArray->pData + pArray->nCount;
    Entry_14008F610* pEntry = FindIf_140529F50(pArray->pData, pEnd, [&pKey](const Entry_14008F610& t) { return pKey == t.pKey; });
    if (pEntry == pEnd)
        return;
    Entry_14008F610* pLast = pEnd - 1;
    if (pEntry != pLast)
    {
        pEntry->Reset();
        sub_000000014008F8C0(&pEntry->nValue, &pLast->nValue);
        pEntry->pKey = pLast->pKey;
    }
    --pArray->nCount;
    pLast->Reset();
}
__forceinline void RemoveL(EntryArray_14008F610* pArray, void* pKey)
{
    Entry_14008F610* pEnd = pArray->pData + pArray->nCount;
    Entry_14008F610* pEntry = FindIf_140529F50(pArray->pData, pEnd, [pKey](const Entry_14008F610& t) { return pKey == t.pKey; });
    if (pEntry == pEnd)
        return;
    Entry_14008F610* pLast = pEnd - 1;
    if (pEntry != pLast)
    {
        pEntry->Reset();
        sub_000000014008F8C0(&pEntry->nValue, &pLast->nValue);
        pEntry->pKey = pLast->pKey;
    }
    --pArray->nCount;
    pLast->Reset();
}
__forceinline void RemoveP(EntryArray_14008F610* pArray, void* const* ppKey)
{
    Entry_14008F610* pEnd = pArray->pData + pArray->nCount;
    Entry_14008F610* pEntry = FindIf_140529F50(pArray->pData, pEnd, [ppKey](const Entry_14008F610& t) { return *ppKey == t.pKey; });
    if (pEntry == pEnd)
        return;
    Entry_14008F610* pLast = pEnd - 1;
    if (pEntry != pLast)
    {
        pEntry->Reset();
        sub_000000014008F8C0(&pEntry->nValue, &pLast->nValue);
        pEntry->pKey = pLast->pKey;
    }
    --pArray->nCount;
    pLast->Reset();
}
__forceinline void RemoveC(EntryArray_14008F610* pArray, void* pKey0)
{
    void* const pKey = pKey0;
    Entry_14008F610* pEnd = pArray->pData + pArray->nCount;
    Entry_14008F610* pEntry = FindIf_140529F50(pArray->pData, pEnd, [&pKey](const Entry_14008F610& t) { return pKey == t.pKey; });
    if (pEntry == pEnd)
        return;
    Entry_14008F610* pLast = pEnd - 1;
    if (pEntry != pLast)
    {
        pEntry->Reset();
        sub_000000014008F8C0(&pEntry->nValue, &pLast->nValue);
        pEntry->pKey = pLast->pKey;
    }
    --pArray->nCount;
    pLast->Reset();
}
void sub_000000014008F610(EntryArray_14008F610* pArray, void* pKey);   // 0x000000014008F610

struct Job_1409541D0;
void sub_000000014090D6F0(Job_1409541D0* pJob);   // 0x000000014090D6F0
extern Job_1409541D0* g_0000000141E168E8;   // 0x0000000141E168E8

// The arrays of callbacks this object registers itself with.
struct World_140529F50
{
    char pad000[8];
    EntryArray_14008F610 t008;              // 0x008
    char pad018[0x10];
    EntryArray_14008F610 t028;              // 0x028
    char pad038[0x10];
    EntryArray_14008F610 t048;              // 0x048
    char pad058[0x5A8 - 0x58];
    EntryArray_14008F610 t5A8;              // 0x5A8
    __forceinline void Remove48(void* p) { Remove_140529F50(&t048, p); }
    __forceinline void Remove58(void* p) { Remove_140529F50(&t5A8, p); }
    __forceinline void Remove(int n, void* p) { Remove_140529F50(n == 48 ? &t048 : &t5A8, p); }
};
struct Registry_14028B4C0;
Registry_14028B4C0* sub_000000014028B4C0();   // 0x000000014028B4C0

struct Owner_140529F50
{
    char pad000[0xF40];
    void* pF40;                             // 0xF40
    void* pF48;                             // 0xF48
    void* pF50;                             // 0xF50
    void* pF58;                             // 0xF58
};

// Lets go of the global job and removes the object's four callbacks.
// 0x0000000140529F50
void sub_0000000140529F50(Owner_140529F50* pOwner)
{
    if (g_0000000141E168E8)
        sub_000000014090D6F0(g_0000000141E168E8);
    g_0000000141E168E8 = nullptr;
    if (pOwner->pF40)
    {
        World_140529F50* pWorld = (World_140529F50*)sub_000000014028B4C0();
        sub_000000014008F610(&pWorld->t008, pOwner->pF40);
    }
    if (pOwner->pF48)
    {
        World_140529F50* pWorld = (World_140529F50*)sub_000000014028B4C0();
        sub_000000014008F610(&pWorld->t028, pOwner->pF48);
    }
    if (pOwner->pF50)
    {
        World_140529F50* pWorld = (World_140529F50*)sub_000000014028B4C0(); RemoveL(&pWorld->t048, pOwner->pF50);
    }
    if (pOwner->pF58)
    {
        World_140529F50* pWorld = (World_140529F50*)sub_000000014028B4C0(); RemoveL(&pWorld->t5A8, pOwner->pF58);
    }
}
