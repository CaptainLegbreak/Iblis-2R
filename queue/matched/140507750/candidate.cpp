// Removes the element at an index by moving the last element into its place and dropping the last one.
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

void Release(void* pItem);   // 0x00000001408AAD30
// iblis: differs the item is passed in rcx

struct Vector3_140507750
{
    float x, y, z;

    Vector3_140507750(const Vector3_140507750& o) { memcpy(this, &o, sizeof(*this)); }
    Vector3_140507750& operator=(const Vector3_140507750& o) { memcpy(this, &o, sizeof(*this)); return *this; }
};

struct Owned_140507750
{
    void* p;

    Owned_140507750(Owned_140507750&& t) : p(t.p) { t.p = nullptr; }
    Owned_140507750& operator=(Owned_140507750&& t)
    {
        void* pNew = t.p;
        t.p = nullptr;
        if (p)
            Release(p);
        p = pNew;
        return *this;
    }
    ~Owned_140507750()
    {
        if (p)
            Release(p);
    }
};

struct Element_140507750
{
    Owned_140507750 tObject;                // 0x00
    Vector3_140507750 tPos;                 // 0x08
    int n14;                                // 0x14
    int n18;                                // 0x18

    Element_140507750(Element_140507750&& t) : tObject(static_cast<Owned_140507750&&>(t.tObject)), tPos(t.tPos), n14(t.n14), n18(t.n18) {}
    Element_140507750& operator=(Element_140507750&& t)
    {
        tObject = static_cast<Owned_140507750&&>(t.tObject);
        tPos = t.tPos;
        n14 = t.n14;
        n18 = t.n18;
        return *this;
    }
};

struct Pool_140507750
{
    char unk0x00[0x38];
    Element_140507750* pFirst;              // 0x38
    Element_140507750* pLast;               // 0x40

    void SwapAndPop(unsigned long long nIndex);
};

// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_140507750(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// 0x0000000140507750
void Pool_140507750::SwapAndPop(unsigned long long nIndex)
{
    DroppedBuffer_140507750(3);
    Element_140507750 tLast(static_cast<Element_140507750&&>(pLast[-1]));
    pFirst[nIndex] = static_cast<Element_140507750&&>(tLast);
    pLast[-1].~Element_140507750();
    --pLast;
}
