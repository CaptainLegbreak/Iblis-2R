// iblis: std:c++17
// Removes the element at an index by moving the last element into its place and dropping the last one.
struct Resource_14091C340
{
    void sub_000000014091C340();   // 0x000000014091C340
};

struct Vector_14059BC70
{
    float x;
    float y;
    float z;
};

struct Owned_14059BC70
{
    Resource_14091C340* p;

    Owned_14059BC70(Owned_14059BC70&& t) : p(t.p) { t.p = nullptr; }
    Owned_14059BC70& operator=(Owned_14059BC70&& t)
    {
        Resource_14091C340* pNew = t.p;
        t.p = nullptr;
        if (p)
            p->sub_000000014091C340();
        p = pNew;
        return *this;
    }
    ~Owned_14059BC70()
    {
        if (p)
            p->sub_000000014091C340();
    }
};

struct Entry_14059BC70
{
    int n00;                                // 0x00
    Vector_14059BC70 t04;                   // 0x04
    int n10;                                // 0x10
    Owned_14059BC70 tOwned;                 // 0x18

    Entry_14059BC70(Entry_14059BC70&& t) : n00(t.n00), t04(t.t04), n10(t.n10), tOwned(static_cast<Owned_14059BC70&&>(t.tOwned)) {}
    Entry_14059BC70& operator=(Entry_14059BC70&& t)
    {
        n00 = t.n00;
        t04 = t.t04;
        n10 = t.n10;
        tOwned = static_cast<Owned_14059BC70&&>(t.tOwned);
        return *this;
    }
};

struct Owner_14059BC70
{
    char pad00[0x38];
    Entry_14059BC70* pBegin;                // 0x38
    Entry_14059BC70* pEnd;                  // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// 0x000000014059BC70
void Owner_14059BC70::RemoveAt(unsigned long long nIndex)
{
    Entry_14059BC70 tLast(static_cast<Entry_14059BC70&&>(pEnd[-1]));
    pBegin[nIndex] = static_cast<Entry_14059BC70&&>(tLast);
    pEnd[-1].~Entry_14059BC70();
    --pEnd;
}
