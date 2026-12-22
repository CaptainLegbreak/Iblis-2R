extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(CRITICAL_SECTION*);

inline void* operator new(unsigned long long, void* p) noexcept { return p; }

struct Buffer_1407ED9C0;
bool sub_00000001407E47E0(Buffer_1407ED9C0* pThis, unsigned int nCapacity);   // 0x00000001407E47E0
Buffer_1407ED9C0* sub_0000000140F50E70(Buffer_1407ED9C0* pThis, const Buffer_1407ED9C0* pOther);   // 0x0000000140F50E70

struct Buffer_1407ED9C0
{
    unsigned int* pData;            // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C
};

struct Id_140F50D30
{
    unsigned int nValue;
    Id_140F50D30(const Id_140F50D30& tOther) : nValue(tOther.nValue) {}
};

struct IdArray_140F50D30
{
    Id_140F50D30* pData;            // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C

    void Assign(const IdArray_140F50D30& tOther)
    {
        if (&tOther == this)
            return;
        Id_140F50D30* pDest = pData;
        const Id_140F50D30* pSource = tOther.pData;
        unsigned int nCount = tOther.nSize;
        if (pSource == pDest)
            return;
        nSize = 0;
        if (!pSource || !nCount)
            return;
        if (nCount > nCapacity)
        {
            if (!sub_00000001407E47E0((Buffer_1407ED9C0*)this, nCount))
                return;
            pDest = pData;
        }
        nSize = nCount;
        int i = 0;
        while (i < nCount)
        {
            new (&pDest[i]) Id_140F50D30(pSource[i]);
            ++i;
            if (!(i < nCount)) return;
        }
    }
};

struct ValueArray_140F50D30
{
    unsigned int* pData;            // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C

    void Assign(const ValueArray_140F50D30& tOther)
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
            if (!sub_00000001407E47E0((Buffer_1407ED9C0*)this, nCount))
                return;
            pDest = pData;
        }
        nSize = nCount;
        memcpy(pDest, pSource, nCount * sizeof(unsigned int));
    }
};

struct Object_140F50D30
{
    char aUnknown00[0x20];
    CRITICAL_SECTION tLock;         // 0x20
    Buffer_1407ED9C0 tBuffer;       // 0x48
    IdArray_140F50D30 tIds;         // 0x58
    ValueArray_140F50D30 tValues;   // 0x68
};

struct Guard_140F50D30
{
    CRITICAL_SECTION* pLock;

    __forceinline explicit Guard_140F50D30(CRITICAL_SECTION* p) : pLock(p) { EnterCriticalSection(pLock); }
    __forceinline ~Guard_140F50D30() { LeaveCriticalSection(pLock); }
};

// Copies the three arrays of pSource into pDest with both objects locked.
// 0x0000000140F50D30
void sub_0000000140F50D30(Object_140F50D30* pSource, Object_140F50D30* pDest)
{
    Guard_140F50D30 tGuardDest(&pDest->tLock);
    Guard_140F50D30 tGuardSource(&pSource->tLock);
    sub_0000000140F50E70(&pDest->tBuffer, &pSource->tBuffer);
    pDest->tIds.Assign(pSource->tIds);
    pDest->tValues.Assign(pSource->tValues);
}
