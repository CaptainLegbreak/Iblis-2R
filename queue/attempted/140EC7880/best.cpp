// iblis: eh:sc
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

struct Point3_140EC7880
{
    float x, y, z;
};

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0
struct Vector_1402DCFB0 : Point3_140EC7880
{
    Vector_1402DCFB0() { sub_00000001402DCFB0(this); }
};

struct Bounds_140EC7880
{
    Vector_1402DCFB0 tMin;                  // 0x00
    Vector_1402DCFB0 tMax;                  // 0x0C
};

struct Shape_140EC7880
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    char pad0C[0x38 - 0x0C];
    Point3_140EC7880 tMin;                  // 0x38
    char pad44[0x48 - 0x44];
    Point3_140EC7880 tMax;                  // 0x48
    char pad54[0x58 - 0x54];
    int n58;                                // 0x58
};

struct ShapeRef_140EC7880
{
    Shape_140EC7880* p;
    ShapeRef_140EC7880(const ShapeRef_140EC7880& o) : p(o.p)
    {
        if (p)
            _InterlockedIncrement(&p->nRefs);
    }
    ~ShapeRef_140EC7880()
    {
        if (_InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(p, 0);
            else
                sub_0000000140771F10(p, 0);
        }
    }
    Shape_140EC7880* operator->() const { return p; }
};

struct Owner_140EC7880
{
    char pad00[0x38];
    Point3_140EC7880 tMin;                  // 0x38
    char pad44[0x48 - 0x44];
    Point3_140EC7880 tMax;                  // 0x48
    char pad54[0x58 - 0x54];
    int n58;                                // 0x58

    void SetShape(const ShapeRef_140EC7880& tShape);
    void sub_0000000140EE6B60(const ShapeRef_140EC7880& tShape);   // 0x0000000140EE6B60
};

// 0x0000000140EC7880
void Owner_140EC7880::SetShape(const ShapeRef_140EC7880& tShape)
{
    {
        ShapeRef_140EC7880 tRef(tShape);
        Vector_1402DCFB0 aBounds[2];
        static_cast<Point3_140EC7880&>(aBounds[0]) = tRef->tMin;
        static_cast<Point3_140EC7880&>(aBounds[1]) = tRef->tMax;
        tMin = aBounds[0];
        tMax = aBounds[1];
    }
    {
        ShapeRef_140EC7880 tRef(tShape);
        n58 = tRef->n58;
    }
    sub_0000000140EE6B60(tShape);
}
