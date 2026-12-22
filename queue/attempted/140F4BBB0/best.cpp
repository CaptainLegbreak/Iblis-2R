// iblis: eh:sc
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

struct Point3_140F4BBB0
{
    float x, y, z;
};

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

void* sub_00000001403264A0(void* pValue);   // 0x00000001403264A0
struct Vector_1403264A0 : Point3_140F4BBB0
{
    Vector_1403264A0() { sub_00000001403264A0(this); }
};

struct Bounds_140F4BBB0
{
    Vector_1403264A0 tMin;                  // 0x00
    Vector_1403264A0 tMax;                  // 0x0C
};

struct Shape_140F4BBB0
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    char pad0C[0x38 - 0x0C];
    Point3_140F4BBB0 tMin;                  // 0x38
    char pad44[0x48 - 0x44];
    Point3_140F4BBB0 tMax;                  // 0x48
    char pad54[0x58 - 0x54];
    int n58;                                // 0x58
};

struct ShapeRef_140F4BBB0
{
    Shape_140F4BBB0* p;
    ShapeRef_140F4BBB0(const ShapeRef_140F4BBB0& o) : p(o.p)
    {
        if (p)
            _InterlockedIncrement(&p->nRefs);
    }
    ~ShapeRef_140F4BBB0()
    {
        if (_InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
    Shape_140F4BBB0* operator->() const { return p; }
};

struct Owner_140F4BBB0
{
    char pad00[0x38];
    Point3_140F4BBB0 tMin;                  // 0x38
    char pad44[0x48 - 0x44];
    Point3_140F4BBB0 tMax;                  // 0x48
    char pad54[0x58 - 0x54];
    int n58;                                // 0x58

    void SetShape(const ShapeRef_140F4BBB0& tShape);
    void sub_0000000140F6AE90(const ShapeRef_140F4BBB0& tShape);   // 0x0000000140F6AE90
};

// 0x0000000140F4BBB0
void Owner_140F4BBB0::SetShape(const ShapeRef_140F4BBB0& tShape)
{
    {
        ShapeRef_140F4BBB0 tRef(tShape);
        Vector_1403264A0 aBounds[2];
        static_cast<Point3_140F4BBB0&>(aBounds[0]) = tRef->tMin;
        static_cast<Point3_140F4BBB0&>(aBounds[1]) = tRef->tMax;
        tMin = aBounds[0];
        tMax = aBounds[1];
    }
    {
        ShapeRef_140F4BBB0 tRef(tShape);
        n58 = tRef->n58;
    }
    sub_0000000140F6AE90(tShape);
}
