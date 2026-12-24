class RefCount_00000001407D5F40;

#pragma pack(push, 4)
struct Entry_1401705E0
{
    struct Shared
    {
        void* pObject;                         // 0x00
        RefCount_00000001407D5F40* pRefCount;  // 0x08
        void MoveFrom(Shared& other)
        {
            pObject = other.pObject;
            pRefCount = other.pRefCount;
            other.pObject = 0;
            other.pRefCount = 0;
        }
    } tShared;                                 // 0x00
    int n10;                               // 0x10
    void* p14;                             // 0x14
    struct { float x, y; } t1C;            // 0x1C
    int n24;                               // 0x24
    int n28;                               // 0x28
    int n2C;                               // 0x2C
    int n30;                               // 0x30

    void MoveFrom(Entry_1401705E0& other)
    {
        tShared.MoveFrom(other.tShared);
        n10 = other.n10;
        p14 = other.p14;
        t1C = other.t1C;
        n24 = other.n24;
        n28 = other.n28;
        n2C = other.n2C;
        n30 = other.n30;
    }
};
#pragma pack(pop)

// non-original: the parameter as a one-member struct passed by value, which gives the original's home slots
struct Param0_1401705E0 { Entry_1401705E0* value; };
// Moves a range of entries into uninitialized storage and returns the end of the copies.
// 0x00000001401705E0
Entry_1401705E0* sub_00000001401705E0(Param0_1401705E0 pFirst_p, Entry_1401705E0* pLast, Entry_1401705E0* pDest)
{
    Entry_1401705E0* pFirst = pFirst_p.value;
    for (; pFirst != pLast; ++pFirst, ++pDest)
        pDest->MoveFrom(*pFirst);
    return pDest;
}
