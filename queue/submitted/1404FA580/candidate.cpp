// Spawns the entity of a described model under the given transform and fills its EnTT record from the description:
// name, placement, the two ids, and a weak reference to the owner.

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class __declspec(novtable) RefCount_140506640
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long nUses;                        // 0x08
    long nWeaks;                       // 0x0C
};

struct String_1400357E0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    String_1400357E0& operator=(const String_1400357E0& o)
    {
        if (this != &o)
            assign(o.pData, o.nSize);
        return *this;
    }
};

struct Vectors_1404FA580 { float m[4][4]; };
struct Point_1404FA580 { float x, y; int n; };
struct Ids_1404FA580 { int a, b; };

struct Weak_1404FA580
{
    void* pObject;                              // 0x00
    RefCount_140506640* pRep;                   // 0x08

    Weak_1404FA580& operator=(const Weak_1404FA580& o)
    {
        RefCount_140506640* const pNew = o.pRep;
        void* const pNewObject = o.pObject;
        if (pNew)
            _InterlockedExchangeAdd(&pNew->nWeaks, 1);
        pObject = pNewObject;
        RefCount_140506640* const pOld = pRep;
        pRep = pNew;
        if (pOld && _InterlockedExchangeAdd(&pOld->nWeaks, -1) == 1)
            pOld->DeleteThis();
        return *this;
    }
};

#pragma pack(push, 4)
struct Record_1404FA580
{
    String_1400357E0 sName;                     // 0x000
    char pad010[0xC0 - 0x10];
    Vectors_1404FA580 tVectors;                 // 0x0C0
    bool bVisible;                              // 0x100
    char pad101[3];
    Point_1404FA580 tFirst;                     // 0x104
    Point_1404FA580 tSecond;                    // 0x110
    bool bSet;                                  // 0x11C
    char pad11D[3];
    int n120;                                   // 0x120
    Ids_1404FA580 tIds;                         // 0x124
    int n12C;                                   // 0x12C
    Weak_1404FA580 tOwner;                      // 0x130
};

struct Model_1404FA580
{
    void* p00;                                  // 0x00
    void* pSource;                              // 0x08
};

struct Desc_1404FA580
{
    Model_1404FA580* pModel;                    // 0x000
    int n08;                                    // 0x008
    Ids_1404FA580 tIds;                         // 0x00C
    int n14;                                    // 0x014
    String_1400357E0 sName;                     // 0x018
    char pad028[0xD0 - 0x28];
    Vectors_1404FA580 tVectors;                 // 0x0D0
    bool bHidden;                               // 0x110
    char pad111[3];
    Point_1404FA580 tFirst;                     // 0x114
    Point_1404FA580 tSecond;                    // 0x120
};
#pragma pack(pop)

struct Registry_140526160;
Record_1404FA580* sub_00000001404FA700(Registry_140526160* pRegistry, unsigned int nEntity);   // 0x00000001404FA700
// iblis: differs record type spelled by this unit
struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
struct Matrix_1404BA490;
unsigned int sub_000000014080BA10(void* pOwner, void* pSource, const Matrix_1404BA490* pMatrix, unsigned int nParent, const char* szName, unsigned char nLayer);   // 0x000000014080BA10

struct Spawn_1404FA580
{
    Registry_140526160* pRegistry;              // 0x00
    Weak_1404FA580 tOwner;                      // 0x08
    const Desc_1404FA580* pDesc;                // 0x18

    void Run(const Matrix_1404BA490* pMatrix);
};

// non-original name: any object with a destructor in scope (here an empty one) makes the compiler lay out the cold
// blocks (assert bodies) in the original's order. The original's own object isn't known.
struct ScopeObject
{
    ~ScopeObject() {}
};
// non-original: stands for inlined code whose byte buffer the compiler dropped again; it frees the home slots as the original has them.
__forceinline void DroppedBuffer_1404FA580(int n) { char aBuffer[16]; aBuffer[n & 15] = 0; }

// 0x00000001404FA580
void Spawn_1404FA580::Run(const Matrix_1404BA490* pMatrix)
{
    DroppedBuffer_1404FA580(3);
       // non-original: no code, see ScopeObject
    const unsigned char nLayer = !pDesc->bHidden;
    Instance_14152C930* pInstance = sub_00000001407EA880();
    const Desc_1404FA580& tDesc = *pDesc;
    const char* szName = tDesc.sName.pData;
    const unsigned int nEntity = sub_000000014080BA10(pInstance, tDesc.pModel->pSource, pMatrix, 0xFFFFF, szName, nLayer);
    Record_1404FA580* pRecord = sub_00000001404FA700(pRegistry, nEntity);
    pRecord->sName = pDesc->sName;
    pRecord->tVectors = pDesc->tVectors;
    pRecord->tFirst = pDesc->tFirst;
    pRecord->tSecond = pDesc->tSecond;
    pRecord->bVisible = pDesc->bHidden;
    pRecord->tIds = pDesc->tIds;
    pRecord->bSet = true;
    pRecord->tOwner = tOwner;
}
