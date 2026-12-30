struct ContactLink_1406FCAA0
{
    int nFixture;                           // 0x00
    int nPrevious;                          // 0x04
    int nNext;                              // 0x08
};
struct Contact_1406FCAA0
{
    char aUnk0x00[0x0C];                    // 0x00
    int nFree;                              // 0x0C
    int n10;                                // 0x10
    ContactLink_1406FCAA0 aLinks[2];        // 0x14
    char aUnk0x2C[0x2C];                    // 0x2C
};
struct JointLink_1406FCAA0
{
    int nBody;                              // 0x00
    int nNext;                              // 0x04
    int n08;                                // 0x08
};
struct Joint_1406FCAA0
{
    char aUnk0x00[0xB0];                    // 0x00
    JointLink_1406FCAA0 aLinks[2];          // 0xB0
    char aUnk0xC8[0x0A];                    // 0xC8
    bool bCollide;                          // 0xD2
    char aUnk0xD3[0x0D];                    // 0xD3
};
struct Filter_1406FCAA0
{
    unsigned short nCategory;               // 0x00
    unsigned short nMask;                   // 0x02
    short nGroup;                           // 0x04
};
struct Fixture_1406FCAA0
{
    char aUnk0x00[0x20];                    // 0x00
    char nShape;                            // 0x20
    char aUnk0x21[0x0F];                    // 0x21
    int nContact;                           // 0x30
    int nContacts;                          // 0x34
    int nBody;                              // 0x38
    char aUnk0x3C[0x44];                    // 0x3C
    Filter_1406FCAA0 tFilter;               // 0x80
    char aUnk0x86[0x12];                    // 0x86
    char nOwner;                            // 0x98
    char aUnk0x99[7];                       // 0x99
};
struct Body_1406FCAA0
{
    int nIndex;                             // 0x000
    char aUnk0x004[0x15C];                  // 0x004
    int nJoint;                             // 0x160
    char aUnk0x164[0x48];                   // 0x164
    char nType;                             // 0x1AC
    char aUnk0x1AD[0x13];                   // 0x1AD
};
struct IdPool_1406FDB70;
int sub_00000001406FDB70(IdPool_1406FDB70* pPool);   // 0x00000001406FDB70
template<class T> struct Pool_1406FCAA0
{
    T* pItems;                              // 0x00
    int nCount;                             // 0x08
    int nCapacity;                          // 0x0C
    int nEnd;                               // 0x10
    int nFree;                              // 0x14

    T& operator[](int nIndex) { return pItems[nIndex]; }
    int Allocate() { return sub_00000001406FDB70(reinterpret_cast<IdPool_1406FDB70*>(this)); }
    void Free(int nIndex)
    {
        pItems[nIndex].nFree = nFree;
        --nCount;
        nFree = nIndex;
    }
};
struct World_1406FCAA0
{
    char aUnk0x000[0x5F8];                  // 0x000
    Pool_1406FCAA0<Body_1406FCAA0> tBodies;         // 0x5F8
    char aUnk0x610[0x18];                   // 0x610
    Pool_1406FCAA0<Fixture_1406FCAA0> tFixtures;    // 0x628
    char aUnk0x640[0x78];                   // 0x640
    Pool_1406FCAA0<Contact_1406FCAA0> tContacts;    // 0x6B8
    char aUnk0x6D0[0x30];                   // 0x6D0
    Pool_1406FCAA0<Joint_1406FCAA0> tJoints;        // 0x700
};
struct Object_1418A2040;
struct Object_1418A2040_2;
bool sub_0000000140714D40(Object_1418A2040* pContact, Object_1418A2040_2* pWorld, int nFixtureA, int nFixtureB);   // 0x0000000140714D40

inline short Abs(short n) { return n < 0 ? static_cast<short>(-n) : n; }
template<class T> inline void Swap(T& a, T& b) { const T t = a; a = b; b = t; }
inline bool ShouldCollide(const Filter_1406FCAA0& a, const Filter_1406FCAA0& b)
{
    if (!(a.nMask & b.nCategory) || !(b.nMask & a.nCategory))
        return false;
    if (!a.nGroup && !b.nGroup)
        return true;
    if (Abs(a.nGroup) == Abs(b.nGroup))
        return a.nGroup > 0 && b.nGroup > 0;
    return a.nGroup <= 0 && b.nGroup <= 0;
}
inline bool ShouldCollide(World_1406FCAA0* pWorld, const Body_1406FCAA0* pA, const Body_1406FCAA0* pB)
{
    if (pA->nType && pB->nType)
        return false;
    int nLink = pA->nJoint;
    while (nLink != -1)
    {
        const Joint_1406FCAA0* const pJoint = &pWorld->tJoints[nLink >> 1];
        const int nSide = nLink & 1;
        nLink = pJoint->aLinks[nSide].nNext;
        const int nOther = pJoint->aLinks[(nSide + 1) & 1].nBody;
        if (nOther == pB->nIndex && !pJoint->bCollide)
            return false;
    }
    return true;
}
inline void AddContact(World_1406FCAA0* pWorld, int nFixtureA, int nFixtureB)
{
    char nShapeA = pWorld->tFixtures[nFixtureA].nShape;
    char nShapeB = pWorld->tFixtures[nFixtureB].nShape;
    const bool bMeshA = nShapeA == 3 || nShapeA == 4;
    const bool bMeshB = nShapeB == 3 || nShapeB == 4;
    if (bMeshA && bMeshB)
        return;
    if (nShapeA < nShapeB)
    {
        Swap(nFixtureA, nFixtureB);
        Swap(nShapeA, nShapeB);
    }
    const int nContact = pWorld->tContacts.Allocate();
    if (nContact != -1)
    {
        if (!sub_0000000140714D40(reinterpret_cast<Object_1418A2040*>(&pWorld->tContacts[nContact]), reinterpret_cast<Object_1418A2040_2*>(pWorld), nFixtureA, nFixtureB))
            pWorld->tContacts.Free(nContact);
    }
}

// Starts a contact between two fixtures whose bounds overlap, unless they have one or must not collide.
// 0x00000001406FCAA0
void sub_00000001406FCAA0(World_1406FCAA0* pWorld, void* pUserA, void* pUserB)
{
    const int nFixtureA = static_cast<int>(reinterpret_cast<long long>(pUserA));
    const int nFixtureB = static_cast<int>(reinterpret_cast<long long>(pUserB));
    if (nFixtureA < 0 || pWorld->tFixtures.nCapacity <= nFixtureA)
        return;
    if (nFixtureB < 0 || pWorld->tFixtures.nCapacity <= nFixtureB)
        return;
    const Fixture_1406FCAA0* const pFixtureA = &pWorld->tFixtures[nFixtureA];
    const Fixture_1406FCAA0* const pFixtureB = &pWorld->tFixtures[nFixtureB];
    const char nOwnerA = pFixtureA->nOwner;
    const char nOwnerB = pFixtureB->nOwner;
    const int nBodyA = pFixtureA->nBody;
    const int nBodyB = pFixtureB->nBody;
    if (nOwnerA == nOwnerB && nBodyA == nBodyB)
        return;
    if (!ShouldCollide(pFixtureA->tFilter, pFixtureB->tFilter))
        return;
    if (pFixtureB->nContacts <= pFixtureA->nContacts)
    {
        int nLink = pFixtureB->nContact;
        while (nLink != -1)
        {
            const int nContact = nLink >> 1;
            const int nSide = nLink & 1;
            const Contact_1406FCAA0* const pContact = &pWorld->tContacts[nContact];
            const ContactLink_1406FCAA0* const pLink = &pContact->aLinks[nSide];
            const ContactLink_1406FCAA0* const pOther = &pContact->aLinks[1 - nSide];
            if (pOther->nFixture == nFixtureA)
                return;
            nLink = pLink->nNext;
        }
    }
    else
    {
        int nLink = pFixtureA->nContact;
        while (nLink != -1)
        {
            const int nContact = nLink >> 1;
            const int nSide = nLink & 1;
            const Contact_1406FCAA0* const pContact = &pWorld->tContacts[nContact];
            const ContactLink_1406FCAA0* const pLink = &pContact->aLinks[nSide];
            const ContactLink_1406FCAA0* const pOther = &pContact->aLinks[1 - nSide];
            if (pOther->nFixture == nFixtureB)
                return;
            nLink = pLink->nNext;
        }
    }
    if (nOwnerA == 1 && nOwnerB == 1 && !ShouldCollide(pWorld, &pWorld->tBodies[nBodyA], &pWorld->tBodies[nBodyB]))
        return;
    AddContact(pWorld, nFixtureA, nFixtureB);
}
