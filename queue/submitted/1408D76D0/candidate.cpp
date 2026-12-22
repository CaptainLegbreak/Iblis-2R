struct Resource_14084CCB0;
void sub_000000014084CCB0(void* pResource);   // 0x000000014084CCB0

// An owning pointer released through 0x14084CCB0.
struct Owned_1408D76D0
{
    Resource_14084CCB0* p;

    Owned_1408D76D0& operator=(Owned_1408D76D0&& other)
    {
        if (p)
            sub_000000014084CCB0(p);
        p = other.p;
        other.p = nullptr;
        return *this;
    }
};

struct Bounds_1408D76D0
{
    long long a[4];                         // 0x00
};

struct Record_1408D76D0
{
    long long nKey;                         // 0x00
    Bounds_1408D76D0 tBounds;               // 0x08
    Owned_1408D76D0 tA;      // 0x28
    Owned_1408D76D0 tB;      // 0x30
    Owned_1408D76D0 tC;      // 0x38
    Owned_1408D76D0 tD;      // 0x40
    Owned_1408D76D0 tE;      // 0x48
    Owned_1408D76D0 tF;      // 0x50
    Owned_1408D76D0 tG;      // 0x58
    Owned_1408D76D0 tH;      // 0x60

    Record_1408D76D0& operator=(Record_1408D76D0&& other);
};

// Move assignment.
// 0x00000001408D76D0
Record_1408D76D0& Record_1408D76D0::operator=(Record_1408D76D0&& other)
{
    nKey = other.nKey;
    tBounds = other.tBounds;
    tA = static_cast<Owned_1408D76D0&&>(other.tA);
    tB = static_cast<Owned_1408D76D0&&>(other.tB);
    tC = static_cast<Owned_1408D76D0&&>(other.tC);
    tD = static_cast<Owned_1408D76D0&&>(other.tD);
    tE = static_cast<Owned_1408D76D0&&>(other.tE);
    tF = static_cast<Owned_1408D76D0&&>(other.tF);
    tG = static_cast<Owned_1408D76D0&&>(other.tG);
    tH = static_cast<Owned_1408D76D0&&>(other.tH);
    return *this;
}
