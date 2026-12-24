extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(CRITICAL_SECTION*);

inline void* operator new(unsigned long long, void* p) noexcept { return p; }

struct Buffer_14077C8A0;
bool sub_00000001407736C0(Buffer_14077C8A0* pThis, unsigned int nCapacity);   // 0x00000001407736C0
Buffer_14077C8A0* sub_0000000140ECCB40(Buffer_14077C8A0* pThis, const Buffer_14077C8A0* pOther);   // 0x0000000140ECCB40

struct Buffer_14077C8A0
{
    unsigned int* pData;            // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C
};

struct Id_140ECCA00
{
    unsigned int nValue;
    Id_140ECCA00(const Id_140ECCA00& tOther) : nValue(tOther.nValue) {}
};

struct IdArray_140ECCA00
{
    Id_140ECCA00* pData;            // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C

    void Assign(const IdArray_140ECCA00& tOther)
    {
        if (&tOther == this)
            return;
        Id_140ECCA00* pDest = pData;
        const Id_140ECCA00* pSource = tOther.pData;
        unsigned int nCount = tOther.nSize;
        if (pSource == pDest)
            return;
        nSize = 0;
        if (!pSource || !nCount)
            return;
        if (nCount > nCapacity)
        {
            if (!sub_00000001407736C0((Buffer_14077C8A0*)this, nCount))
                return;
            pDest = pData;
        }
        nSize = nCount;
        int i = 0;
        while (i < nCount)
        {
            new (&pDest[i]) Id_140ECCA00(pSource[i]);
            ++i;
            if (!(i < nCount)) return;
        }
    }
};

struct ValueArray_140ECCA00
{
    unsigned int* pData;            // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C

    void Assign(const ValueArray_140ECCA00& tOther)
    {
        if (&tOther == this)
            return;
        const unsigned int* pSource = tOther.pData;
        unsigned int* pDest = pData;
        unsigned int nCount = tOther.nSize;
        if (pSource == pDest)
            return;
        nSize = 0;
        if (!pSource || !nCount)
            return;
        if (nCount > nCapacity)
        {
            if (!sub_00000001407736C0((Buffer_14077C8A0*)this, nCount))
                return;
            pDest = pData;
        }
        nSize = nCount;
        memcpy(pDest, pSource, nCount * sizeof(unsigned int));
    }
};

struct Object_140ECCA00
{
    char aUnknown00[0x20];
    CRITICAL_SECTION tLock;         // 0x20
    Buffer_14077C8A0 tBuffer;       // 0x48
    IdArray_140ECCA00 tIds;         // 0x58
    ValueArray_140ECCA00 tValues;   // 0x68
};

struct Guard_140ECCA00
{
    CRITICAL_SECTION* pLock;

    __forceinline explicit Guard_140ECCA00(CRITICAL_SECTION* p) : pLock(p) { EnterCriticalSection(pLock); }
    __forceinline ~Guard_140ECCA00() { LeaveCriticalSection(pLock); }
};

// Copies the three arrays of pSource into pDest with both objects locked.
// 0x0000000140ECCA00
void sub_0000000140ECCA00(Object_140ECCA00* pSource, Object_140ECCA00* pDest)
{
    Guard_140ECCA00 tGuardDest(&pDest->tLock);
    Guard_140ECCA00 tGuardSource(&pSource->tLock);
    sub_0000000140ECCB40(&pDest->tBuffer, &pSource->tBuffer);
    pDest->tIds.Assign(pSource->tIds);
    pDest->tValues.Assign(pSource->tValues);
}
