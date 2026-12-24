// Spawns the entity of a described model under the given transform and fills its EnTT record from the description:
// name, placement, the two ids, and a weak reference to the owner.

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class __declspec(novtable) RefCount_140575050
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                        // 0x08
    long volatile nWeaks;                       // 0x0C
};

struct String_140035890
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    String_140035890& operator=(const String_140035890& o)
    {
        if (this != &o)
            assign(o.pData, o.nSize);
        return *this;
    }
};

struct Vectors_140568F90 { float m[4][4]; };
struct Point_140568F90 { float x, y; int n; };
struct Ids_140568F90 { int a, b; };

struct Weak_140568F90
{
    void* pObject;                              // 0x00
    RefCount_140575050* pRep;                   // 0x08

    Weak_140568F90& operator=(const Weak_140568F90& o)
    {
        RefCount_140575050* const pNew = o.pRep;
        void* const pNewObject = o.pObject;
        if (pNew)
            _InterlockedExchangeAdd(&pNew->nWeaks, 1);
        pObject = pNewObject;
        RefCount_140575050* const pOld = pRep;
        pRep = pNew;
        if (pOld && _InterlockedExchangeAdd(&pOld->nWeaks, -1) == 1)
            pOld->DeleteThis();
        return *this;
    }
};

#pragma pack(push, 4)
struct Record_140568F90
{
    String_140035890 sName;                     // 0x000
    char pad010[0xC0 - 0x10];
    Vectors_140568F90 tVectors;                 // 0x0C0
    bool bVisible;                              // 0x100
    char pad101[3];
    Point_140568F90 tFirst;                     // 0x104
    Point_140568F90 tSecond;                    // 0x110
    bool bSet;                                  // 0x11C
    char pad11D[3];
    int n120;                                   // 0x120
    Ids_140568F90 tIds;                         // 0x124
    int n12C;                                   // 0x12C
    Weak_140568F90 tOwner;                      // 0x130
};

struct Model_140568F90
{
    void* p00;                                  // 0x00
    void* pSource;                              // 0x08
};

struct Desc_140568F90
{
    Model_140568F90* pModel;                    // 0x000
    int n08;                                    // 0x008
    Ids_140568F90 tIds;                         // 0x00C
    int n14;                                    // 0x014
    String_140035890 sName;                     // 0x018
    char pad028[0xD0 - 0x28];
    Vectors_140568F90 tVectors;                 // 0x0D0
    bool bHidden;                               // 0x110
    char pad111[3];
    Point_140568F90 tFirst;                     // 0x114
    Point_140568F90 tSecond;                    // 0x120
};
#pragma pack(pop)

struct Registry_140594A90;
Record_140568F90* sub_0000000140569110(Registry_140594A90* pRegistry, unsigned int nEntity);   // 0x0000000140569110
// iblis: differs record type spelled by this unit
struct Instance_1415BB0D0;
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30
struct Matrix_140528D70;
unsigned int sub_000000014087CC20(void* pOwner, void* pSource, const Matrix_140528D70* pMatrix, unsigned int nParent, const char* szName, unsigned char nLayer);   // 0x000000014087CC20

struct Spawn_140568F90
{
    Registry_140594A90* pRegistry;              // 0x00
    Weak_140568F90 tOwner;                      // 0x08
    const Desc_140568F90* pDesc;                // 0x18

    void Run(const Matrix_140528D70* pMatrix);
};

// 0x0000000140568F90
void Spawn_140568F90::Run(const Matrix_140528D70* pMatrix)
{
    const unsigned char nLayer = !pDesc->bHidden;
    Instance_1415BB0D0* pInstance = sub_000000014085BA30();
    const Desc_140568F90& tDesc = *pDesc;
    const char* szName = tDesc.sName.pData;
    const unsigned int nEntity = sub_000000014087CC20(pInstance, tDesc.pModel->pSource, pMatrix, 0xFFFFF, szName, nLayer);
    Record_140568F90* pRecord = sub_0000000140569110(pRegistry, nEntity);
    pRecord->sName = pDesc->sName;
    pRecord->tVectors = pDesc->tVectors;
    pRecord->tFirst = pDesc->tFirst;
    pRecord->tSecond = pDesc->tSecond;
    pRecord->bVisible = pDesc->bHidden;
    pRecord->tIds = pDesc->tIds;
    pRecord->bSet = true;
    pRecord->tOwner = tOwner;
}
