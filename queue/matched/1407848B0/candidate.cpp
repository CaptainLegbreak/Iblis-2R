struct Class_1407848B0;
struct Object_1407848B0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual Class_1407848B0* GetClass();

    char unk0x08[0x14 - 0x08];
    unsigned short nFlags;                  // 0x14
    char unk0x16[0x48 - 0x16];
    void* pOwner;                           // 0x48
};

// A member of a class: its type (the top bit says that it is an array of them) and where it is in the object.
struct Field_1407848B0
{
    void* p00;                              // 0x00
    unsigned int nType;                     // 0x08
    unsigned int n0C;                       // 0x0C
    unsigned int nOffset;                   // 0x10

    bool IsArray() const { return (bool)(unsigned char)(nType >> 31); }
};
struct Fields_1407848B0
{
    char unk0x00[0x30];
    Field_1407848B0** ppFields;             // 0x30
    unsigned int nFields;                   // 0x38
};
struct Info_1407848B0
{
    Fields_1407848B0* pFields;              // 0x00
};
struct Class_1407848B0
{
    char unk0x00[0x10];
    Info_1407848B0* pInfo;                  // 0x10
};

struct RefCounted_140778900;
void sub_00000001407850B0(char* pObject, RefCounted_140778900** ppItem);   // 0x00000001407850B0

struct Array_140775090
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
bool sub_0000000140775090(Array_140775090* pArray, unsigned int nCount);   // 0x0000000140775090

struct ObjectArray_1407848B0
{
    Object_1407848B0** ppData;              // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
struct Items_1407848B0
{
    Object_1407848B0** ppItems;             // 0x00
    unsigned int nItems;                    // 0x08
};

struct Collector_1407848B0
{
    void* p00;                              // 0x00
    void* pOwner;                           // 0x08
    char unk0x10[0x18];
    ObjectArray_1407848B0 tObjects;         // 0x28

    void Collect(Object_1407848B0* pObject);
    __forceinline void Visit(Object_1407848B0* const pObject, Object_1407848B0** const ppItem)
    {
        if (*ppItem)
        {
            sub_00000001407850B0((char*)pObject, (RefCounted_140778900**)ppItem);
            if (!((*ppItem)->nFlags & 5))
                Collect(*ppItem);
        }
    }
};

// Marks an object as taken and collects it after every object that its members refer to.
// 0x00000001407848B0
void Collector_1407848B0::Collect(Object_1407848B0* pObject)
{
    pObject->nFlags |= 1;
    pObject->pOwner = pOwner;
    Info_1407848B0* const* const ppInfo = &pObject->GetClass()->pInfo;
    const Fields_1407848B0* const pFields = (*ppInfo)->pFields;
    const unsigned int nFields = pFields->nFields;
    const Field_1407848B0* const* ppField = pFields->ppFields;
    for (unsigned int n = 0; n < nFields; ++n)
    {
        const Field_1407848B0* const pField = ppField[n];
        if ((pField->nType & 0x7FFFFFFF) != 0x13)
            continue;
        char* const pMember = (char*)pObject + pField->nOffset;
        if (pField->IsArray())
        {
            Items_1407848B0* const pItems = (Items_1407848B0*)pMember;
            for (unsigned int i = 0; i < pItems->nItems; ++i)
                Visit(pObject, &pItems->ppItems[i]);
        }
        else
            Visit(pObject, (Object_1407848B0**)pMember);
    }
    const unsigned int nOld = tObjects.nSize;
    const unsigned int nNew = nOld + 1;
    if (nOld >= tObjects.nCapacity)
    {
        unsigned int nWanted;
        if (nNew == 0)
            nWanted = nNew + 8;
        else
        {
            nWanted = nNew + 8 + nNew / 2;
            if (nWanted < nNew)
                return;
        }
        if (!sub_0000000140775090((Array_140775090*)&tObjects, nWanted))
            return;
    }
    Object_1407848B0** const ppSlot = &tObjects.ppData[nOld];
    tObjects.nSize = nNew;
    if (ppSlot)
        *ppSlot = pObject;
}
