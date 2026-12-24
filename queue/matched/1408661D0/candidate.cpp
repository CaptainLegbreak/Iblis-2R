struct Resource_1407DBB70;
void sub_00000001407DBB70(void* pResource);   // 0x00000001407DBB70

// An owning pointer released through 0x1407DBB70.
struct Owned_1408661D0
{
    Resource_1407DBB70* p;

    Owned_1408661D0& operator=(Owned_1408661D0&& other)
    {
        if (p)
            sub_00000001407DBB70(p);
        p = other.p;
        other.p = nullptr;
        return *this;
    }
};

struct Bounds_1408661D0
{
    long long a[4];                         // 0x00
};

struct Record_1408661D0
{
    long long nKey;                         // 0x00
    Bounds_1408661D0 tBounds;               // 0x08
    Owned_1408661D0 tA;      // 0x28
    Owned_1408661D0 tB;      // 0x30
    Owned_1408661D0 tC;      // 0x38
    Owned_1408661D0 tD;      // 0x40
    Owned_1408661D0 tE;      // 0x48
    Owned_1408661D0 tF;      // 0x50
    Owned_1408661D0 tG;      // 0x58
    Owned_1408661D0 tH;      // 0x60

    Record_1408661D0& operator=(Record_1408661D0&& other);
};

// Move assignment.
// 0x00000001408661D0
Record_1408661D0& Record_1408661D0::operator=(Record_1408661D0&& other)
{
    nKey = other.nKey;
    tBounds = other.tBounds;
    tA = static_cast<Owned_1408661D0&&>(other.tA);
    tB = static_cast<Owned_1408661D0&&>(other.tB);
    tC = static_cast<Owned_1408661D0&&>(other.tC);
    tD = static_cast<Owned_1408661D0&&>(other.tD);
    tE = static_cast<Owned_1408661D0&&>(other.tE);
    tF = static_cast<Owned_1408661D0&&>(other.tF);
    tG = static_cast<Owned_1408661D0&&>(other.tG);
    tH = static_cast<Owned_1408661D0&&>(other.tH);
    return *this;
}
