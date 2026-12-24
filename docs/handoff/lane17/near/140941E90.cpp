struct Vec3
{
    float x, y, z;
    Vec3() {}
    Vec3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    Vec3 operator*(float f) const { return Vec3(x * f, y * f, z * f); }
    Vec3 operator-(const Vec3& t) const { return Vec3(x - t.x, y - t.y, z - t.z); }
    Vec3& operator-=(const Vec3& t) { x -= t.x; y -= t.y; z -= t.z; return *this; }
};
inline Vec3 operator*(float f, const Vec3& t) { return Vec3(f * t.x, f * t.y, f * t.z); }
struct Entry_140945330
{
    char a00[0x18];
    unsigned int nIndex;                             // 0x18
    Vec3 tFirst;                            // 0x1C
    Vec3 tSecond;                           // 0x28
    char a34[0x68 - 0x34];
};
struct EntryArray_14093F9D0
{
    Entry_140945330* pData;                 // 0x00
    unsigned int nSize;                     // 0x08
};
struct Item_140941E90
{
    char a00[0x28];
    Vec3 tPosition;                         // 0x28
    char a34[0x50 - 0x34];
};
struct Items_140941E90
{
    Item_140941E90* pData;                  // 0x00
    unsigned int nSize;                     // 0x08
};
struct State_140EDCBF0;
void sub_0000000140EDCBF0(State_140EDCBF0* pState, bool bContinue);   // 0x0000000140EDCBF0
struct State_140EE1550;
void sub_0000000140EE1550(State_140EE1550* pState, bool bContinue);   // 0x0000000140EE1550
struct Object_1409CBAD0;
bool sub_00000001409CBAD0(Object_1409CBAD0* pObject);   // 0x00000001409CBAD0
struct Context_140941E90;

struct Owner_140945330
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual bool AddEntries(const Items_140941E90* pItems, EntryArray_14093F9D0* pEntries, void* pView) const;   // 0x60
    char aObject[0x1E1 - 8];                // 0x08
    bool b1E1;                              // 0x1E1
    char a1E2[0x2D4 - 0x1E2];
    float fDepth;                           // 0x2D4
    char a2D8[0x334 - 0x2D8];
    bool b334;                              // 0x334
    char a335[3];
    bool bCustom;                           // 0x338
    char a339[0x344 - 0x339];
    int nMode;                              // 0x344
    bool UsesBoth() const { return nMode != 0 && !b1E1; }
    int Kind() const { return nMode == 0 ? 0 : b1E1 ? 1 : 2; }
    bool UsesOne() const { return nMode == 0; }
    char aFirst[0x4B8 - 0x348];             // 0x348
    char aSecond[8];                        // 0x4B8

    bool AddEntry(EntryArray_14093F9D0& tEntries) const;   // 0x0000000140945330
};
bool sub_0000000140944DC0(Owner_140945330* pOwner, Context_140941E90* pContext, const Items_140941E90* pItems, bool bFirst);   // 0x0000000140944DC0
bool sub_0000000140945070(Owner_140945330* pOwner);   // 0x0000000140945070
bool sub_000000014094BE70(Owner_140945330* pOwner, Context_140941E90* pContext, const Items_140941E90* pItems, void* pOut);   // 0x000000014094BE70
bool sub_000000014094B8A0(Owner_140945330* pOwner, Context_140941E90* pContext, const Items_140941E90* pItems, void* pOut);   // 0x000000014094B8A0

inline bool Build(Owner_140945330* pOwner, const Items_140941E90* pItems, void* pOut)
{
    const volatile int* p = &pOwner->nMode; const int nMode = *p; if (nMode != 0 && !pOwner->b1E1) return sub_000000014094BE70(pOwner, nullptr, pItems, pOut); if (nMode == 0) return sub_000000014094B8A0(pOwner, nullptr, pItems, pOut); return true;
}
inline bool Reset(Owner_140945330* pOwner)
{
    if (pOwner->UsesBoth())
        sub_0000000140EDCBF0((State_140EDCBF0*)pOwner->aSecond, false);
    else if (pOwner->UsesOne())
        sub_0000000140EE1550((State_140EE1550*)pOwner->aFirst, false);
    return true;
}

// Runs the steps the flags ask for on one drawn object; the entries it adds are moved along each item's position by the object's depth.
// 0x0000000140941E90
bool sub_0000000140941E90(Owner_140945330* pThis, Owner_140945330* pOwner, EntryArray_14093F9D0* pEntries, void* pView, bool bFirst, Context_140941E90* pContext, const Items_140941E90* pItems, unsigned int nFlags, void* pOut)
{
    if (nFlags & 4)
    {
        if (!sub_0000000140944DC0(pOwner, pContext, pItems, bFirst))
            return false;
        pThis->b334 = false;
    }
    if (nFlags & 8)
    {
        if (!sub_0000000140945070(pOwner))
            return false;
    }
    if (nFlags & 0x10)
    {
        if (!Build(pOwner, pItems, pOut))
            return false;
    }
    if (nFlags & 0x20)
        Reset(pOwner);
    if (nFlags & 0x80)
    {
        unsigned int nEntry = pEntries->nSize;
        bool bAdded;
        if (!pOwner->bCustom)
            bAdded = pOwner->AddEntry(*pEntries);
        else
            bAdded = pOwner->AddEntries(pItems, pEntries, pView);
        if (!bAdded)
            return false;
        const float fDepth = pOwner->fDepth;
        if (fDepth != 0.0f)
        {
            for (; nEntry < pEntries->nSize; ++nEntry)
            {
                const Vec3 v = fDepth * pItems->pData[pEntries->pData[nEntry].nIndex].tPosition;
                Entry_140945330* pData = pEntries->pData; pData[nEntry].tFirst -= v; pData[nEntry].tSecond -= v;
            }
        }
    }
    if (nFlags & 0x40) { if (!sub_00000001409CBAD0((Object_1409CBAD0*)pOwner->aObject)) return false; } return true;
}
