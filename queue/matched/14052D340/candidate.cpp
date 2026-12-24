// iblis: std:c++17
// Removes the element at an index by moving the last element into its place and dropping the last one.
struct Resource_1408AAD30
{
    void Release();   // 0x00000001408AAD30
};

struct Vector_14052D340
{
    float x;
    float y;
    float z;
};

struct Owned_14052D340
{
    Resource_1408AAD30* p;

    Owned_14052D340(Owned_14052D340&& t) : p(t.p) { t.p = nullptr; }
    Owned_14052D340& operator=(Owned_14052D340&& t)
    {
        Resource_1408AAD30* pNew = t.p;
        t.p = nullptr;
        if (p)
            p->Release();
        p = pNew;
        return *this;
    }
    ~Owned_14052D340()
    {
        if (p)
            p->Release();
    }
};

struct Entry_14052D340
{
    int n00;                                // 0x00
    Vector_14052D340 t04;                   // 0x04
    int n10;                                // 0x10
    Owned_14052D340 tOwned;                 // 0x18

    Entry_14052D340(Entry_14052D340&& t) : n00(t.n00), t04(t.t04), n10(t.n10), tOwned(static_cast<Owned_14052D340&&>(t.tOwned)) {}
    Entry_14052D340& operator=(Entry_14052D340&& t)
    {
        n00 = t.n00;
        t04 = t.t04;
        n10 = t.n10;
        tOwned = static_cast<Owned_14052D340&&>(t.tOwned);
        return *this;
    }
};

struct Owner_14052D340
{
    char pad00[0x38];
    Entry_14052D340* pBegin;                // 0x38
    Entry_14052D340* pEnd;                  // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// 0x000000014052D340
void Owner_14052D340::RemoveAt(unsigned long long nIndex)
{
    Entry_14052D340 tLast(static_cast<Entry_14052D340&&>(pEnd[-1]));
    pBegin[nIndex] = static_cast<Entry_14052D340&&>(tLast);
    pEnd[-1].~Entry_14052D340();
    --pEnd;
}
