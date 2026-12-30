void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct Array_140865E70
{
    unsigned int* pData;                    // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10: the top bit says who owns the memory
    unsigned int* begin() const { return pData; }
    unsigned int* end() const { return pData + nSize; }
};
void sub_0000000140865E70(Array_140865E70* pThis, unsigned long long nRequired);   // 0x0000000140865E70
struct Use_140863C50
{
    unsigned int nSlot;                     // 0x00
    unsigned int nRefs;                              // 0x04
};
struct Slot_140863C50
{
    unsigned long long nKey;                // 0x00
    Use_140863C50 tUse;                     // 0x08
    Slot_140863C50& operator=(const Slot_140863C50& t) { nKey = t.nKey; tUse = t.tUse; return *this; }
};
inline void Move(Slot_140863C50* p, Slot_140863C50* pEnd, Slot_140863C50* pTo) { for (; p != pEnd; ++p, ++pTo) *pTo = *p; }
struct Slots_140863C50
{
    Slot_140863C50* pData;                  // 0x00
    unsigned long long nSize;               // 0x08

    __forceinline Slot_140863C50* begin() const { return pData; }
    __forceinline Slot_140863C50* end() const { return pData + nSize; }
    __forceinline void Erase(Slot_140863C50* pItem)
    {
        Slot_140863C50* const pEnd = end(); for (Slot_140863C50* p = pItem + 1; p != pEnd; ++p)
            p[-1] = *p;
        --nSize;
    }
};
static __forceinline void PushBack(Array_140865E70& tArray, const unsigned int& nValue)
{
    const unsigned int* pValue = &nValue;
    const unsigned long long nIndex = pValue - tArray.pData;
    if (tArray.nSize == (tArray.nCapacity & 0x7FFFFFFFFFFFFFFF))
        sub_0000000140865E70(&tArray, (tArray.nCapacity & 0x7FFFFFFFFFFFFFFF) + 1);
    unsigned int* const pTo = tArray.pData + tArray.nSize;
    if (nIndex < tArray.nSize)
        pValue = tArray.pData + nIndex;
    *pTo = *pValue;
    ++tArray.nSize;
}
static __forceinline int Add(Use_140863C50& t, int n) { t.nRefs += n; return t.nRefs; }
inline bool Contains(const Array_140865E70& t, const unsigned int& nValue) { for (const unsigned int& n : t) if (n == nValue) return true; return false; }
inline bool Has(const Array_140865E70& t, unsigned int nValue) { for (const unsigned int n : t) if (n == nValue) return true; return false; }
inline const unsigned int* Find(const Array_140865E70& t, unsigned int nValue) { const unsigned int* p = t.begin(); const unsigned int* const pEnd = t.end(); for (; p != pEnd; ++p) if (*p == nValue) return p; return pEnd; }
// Hands out the slots of a decal texture array.
struct DecalSlots_140863C50
{
    const char* szName;                     // 0x00
    void* p08;                              // 0x08
    Array_140865E70 tFree;                  // 0x10
    Slots_140863C50 tUsed;                  // 0x28

    void sub_0000000140863C50(unsigned int nSlot);
};

// Gives a slot back; it is free again when its last user is gone.
// 0x0000000140863C50
void DecalSlots_140863C50::sub_0000000140863C50(unsigned int nSlot)
{
    if (nSlot == 0xFFFF)
        return;
    if (Contains(tFree, nSlot))
        return;
    for (Slot_140863C50& tSlot : tUsed)
    {
        if (tSlot.tUse.nSlot == nSlot)
        {
            Use_140863C50& tUse = tSlot.tUse; if (--tUse.nRefs == 0)
            {
                PushBack(tFree, tUse.nSlot);
                tUsed.Erase(&tSlot);
            }
            return;
        }
    }
    sub_0000000140B57020("Render", 4, "<>", 0, "Failed to free slot %d from decal texture array %s", nSlot, szName);
}
