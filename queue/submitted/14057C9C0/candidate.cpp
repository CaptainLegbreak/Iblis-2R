struct Inner_14051EDB0
{
    unsigned long long aPad[11];

    Inner_14051EDB0(Inner_14051EDB0&& other) noexcept;   // 0x000000014051EDB0
};

struct OptionalByte_14057C9C0
{
    unsigned char nVal;
    bool bHasVal;

    OptionalByte_14057C9C0(OptionalByte_14057C9C0&& other) noexcept
        : bHasVal(other.bHasVal)
    {
        if (bHasVal)
            nVal = other.nVal;
    }
};

struct UniquePtr_14057C9C0
{
    void* pPtr;

    UniquePtr_14057C9C0(UniquePtr_14057C9C0&& other) noexcept
        : pPtr(other.pPtr)
    {
        other.pPtr = nullptr;
    }
};

struct Obj_14057C9C0
{
    int n00;                            // 0x00
    Inner_14051EDB0 t08;                // 0x08
    int n60;                            // 0x60
    Inner_14051EDB0 t68;                // 0x68
    unsigned char nC0;                  // 0xC0
    OptionalByte_14057C9C0 tC1;         // 0xC1
    void* pC8;                          // 0xC8
    UniquePtr_14057C9C0 tD0;            // 0xD0

    Obj_14057C9C0(Obj_14057C9C0&& other) noexcept;
};

// 0x000000014057C9C0
Obj_14057C9C0::Obj_14057C9C0(Obj_14057C9C0&& other) noexcept
    : n00(other.n00)
    , t08(static_cast<Inner_14051EDB0&&>(other.t08))
    , n60(other.n60)
    , t68(static_cast<Inner_14051EDB0&&>(other.t68))
    , nC0(other.nC0)
    , tC1(static_cast<OptionalByte_14057C9C0&&>(other.tC1))
    , pC8(other.pC8)
    , tD0(static_cast<UniquePtr_14057C9C0&&>(other.tD0))
{
}
