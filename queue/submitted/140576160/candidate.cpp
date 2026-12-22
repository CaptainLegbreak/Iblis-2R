// Removes the element at an index by moving the last element into its place and dropping the last one.
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

void sub_000000014091C340(void* pItem);   // 0x000000014091C340
// iblis: differs the item is passed in rcx

struct Vector3_140576160
{
    float x, y, z;

    Vector3_140576160(const Vector3_140576160& o) { memcpy(this, &o, sizeof(*this)); }
    Vector3_140576160& operator=(const Vector3_140576160& o) { memcpy(this, &o, sizeof(*this)); return *this; }
};

struct Owned_140576160
{
    void* p;

    Owned_140576160(Owned_140576160&& t) : p(t.p) { t.p = nullptr; }
    Owned_140576160& operator=(Owned_140576160&& t)
    {
        void* pNew = t.p;
        t.p = nullptr;
        if (p)
            sub_000000014091C340(p);
        p = pNew;
        return *this;
    }
    ~Owned_140576160()
    {
        if (p)
            sub_000000014091C340(p);
    }
};

struct Element_140576160
{
    Owned_140576160 tObject;                // 0x00
    Vector3_140576160 tPos;                 // 0x08
    int n14;                                // 0x14
    int n18;                                // 0x18

    Element_140576160(Element_140576160&& t) : tObject(static_cast<Owned_140576160&&>(t.tObject)), tPos(t.tPos), n14(t.n14), n18(t.n18) {}
    Element_140576160& operator=(Element_140576160&& t)
    {
        tObject = static_cast<Owned_140576160&&>(t.tObject);
        tPos = t.tPos;
        n14 = t.n14;
        n18 = t.n18;
        return *this;
    }
};

struct Pool_140576160
{
    char unk0x00[0x38];
    Element_140576160* pFirst;              // 0x38
    Element_140576160* pLast;               // 0x40

    void SwapAndPop(unsigned long long nIndex);
};

// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_140576160(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// 0x0000000140576160
void Pool_140576160::SwapAndPop(unsigned long long nIndex)
{
    DroppedBuffer_140576160(3);
    Element_140576160 tLast(static_cast<Element_140576160&&>(pLast[-1]));
    pFirst[nIndex] = static_cast<Element_140576160&&>(tLast);
    pLast[-1].~Element_140576160();
    --pLast;
}
