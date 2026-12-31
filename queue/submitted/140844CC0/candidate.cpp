// Swaps two elements through a temporary.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
 IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_14025D300
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10
    char aBuffer[0xA0];                       // 0x18
    void Free() { if (nCapacity >= 0) { char* p = pData; sub_0000000140B3AC60()->Free(p); } }

// non-original: noalias, link-time code generation knew which memory the callees marked with it leave alone, the caller's locals among it.
    __declspec(noalias) String_14025D300(String_14025D300&& other);   // 0x000000014025D300
};

struct Inner_140533B80
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
    char aBuffer[0x80];                 // 0x18
    void Free() { if (nCapacity >= 0) { char* p = pData; sub_0000000140B3AC60()->Free(p); } }

    __declspec(noalias) Inner_140533B80(Inner_140533B80&& tOther);   // 0x0000000140488300
};

struct String_14007A040
{
    __declspec(noalias) void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

struct Record_140845BD0;
 Record_140845BD0* sub_0000000140845BD0(Record_140845BD0* pThis, Record_140845BD0* pOther);   // 0x0000000140845BD0

inline void Release(void* p) { sub_0000000140B3AC60()->Free(p); }
inline void ReleaseN(void* const p) { IAllocator_415AEB00* const pAllocator = sub_0000000140B3AC60(); pAllocator->Free(p); }
template <class T> __forceinline void FreeText(T& t)
{
    if (t.nCapacity >= 0) { char* volatile& pData = (char* volatile&)t.pData; char* const p = pData; sub_0000000140B3AC60()->Free(p); }
}

struct Entry_140844CC0
{
    String_14025D300 sName;                 // 0x000
    Inner_140533B80 sText;                  // 0x0B8
    int n150;                               // 0x150
    int n154;                               // 0x154
    int n158;                               // 0x158
    float f15C;                             // 0x15C
    float f160;                             // 0x160
    float f164;                             // 0x164
    int n168;                               // 0x168

    Entry_140844CC0(Entry_140844CC0&& t) : sName(static_cast<String_14025D300&&>(t.sName)), sText(static_cast<Inner_140533B80&&>(t.sText)), n150(t.n150), n154(t.n154), n158(t.n158), f15C(t.f15C), f160(t.f160), f164(t.f164), n168(t.n168) {}
    Entry_140844CC0& operator=(Entry_140844CC0&& t)
    {
        ((String_14007A040*)&sName)->MoveFrom((String_14007A040&)t.sName);
        ((String_14007A040*)&sText)->MoveFrom((String_14007A040&)t.sText);
        n150 = t.n150;
        n154 = t.n154;
        n158 = t.n158;
        f15C = t.f15C;
        f160 = t.f160;
        f164 = t.f164;
        n168 = t.n168;
        return *this;
    }
    ~Entry_140844CC0()
    {
        FreeText(sText); FreeText(sName);
    }
};

struct Pool_140844CC0
{
    char unk0x00[0x38];
    Entry_140844CC0* pElements;             // 0x38
};

// 0x0000000140844CC0
void sub_0000000140844CC0(Pool_140844CC0* pPool, unsigned long long nIndexA, unsigned long long nIndexB)
{
    Entry_140844CC0& tA = pPool->pElements[nIndexA];
    Entry_140844CC0& tB = pPool->pElements[nIndexB];
    Entry_140844CC0 tTmp(static_cast<Entry_140844CC0&&>(tA));
    sub_0000000140845BD0((Record_140845BD0*)&tA, (Record_140845BD0*)&tB);
    tB = static_cast<Entry_140844CC0&&>(tTmp);
}
