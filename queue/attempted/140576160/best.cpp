void sub_000000014091C340(void* pObject);   // 0x000000014091C340

struct Vector3_140576160
{
    float x, y, z;
};
struct Element_140576160
{
    void* pObject;                          // 0x00
    Vector3_140576160 tPos;                 // 0x08
    int n14;                                // 0x14
    int n18;                                // 0x18

    __forceinline Element_140576160(Element_140576160&& tOther)
    {
        pObject = tOther.pObject;
        tOther.pObject = 0;
        tPos = tOther.tPos;
        n14 = tOther.n14;
        n18 = tOther.n18;
    }
    __forceinline Element_140576160& operator=(Element_140576160&& tOther)
    {
        if (pObject)
            sub_000000014091C340(pObject);
        pObject = tOther.pObject;
        tOther.pObject = 0;
        tPos = tOther.tPos;
        n14 = tOther.n14;
        n18 = tOther.n18;
        return *this;
    }
    __forceinline ~Element_140576160()
    {
        if (pObject)
            sub_000000014091C340(pObject);
    }
};

struct Pool_140576160
{
    char unk0x00[0x38];
    Element_140576160* pFirst;              // 0x38
    Element_140576160* pLast;               // 0x40

    void SwapAndPop(unsigned long long nIndex);
};

// Removes an element by moving the last one into its place.
// 0x0000000140576160
void Pool_140576160::SwapAndPop(unsigned long long nIndex)
{
    Element_140576160 tLast(static_cast<Element_140576160&&>(pLast[-1]));
    pFirst[nIndex] = static_cast<Element_140576160&&>(tLast);
    pLast[-1].~Element_140576160();
    --pLast;
}
