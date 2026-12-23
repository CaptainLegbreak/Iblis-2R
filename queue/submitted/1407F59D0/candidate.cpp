struct Class_1407F59D0;
struct Object_1407F59D0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual Class_1407F59D0* GetClass();

    char unk0x08[0x14 - 0x08];
    unsigned short nFlags;                  // 0x14
    char unk0x16[0x48 - 0x16];
    void* pOwner;                           // 0x48
};

// A member of a class: its type (the top bit says that it is an array of them) and where it is in the object.
struct Field_1407F59D0
{
    void* p00;                              // 0x00
    unsigned int nType;                     // 0x08
    unsigned int n0C;                       // 0x0C
    unsigned int nOffset;                   // 0x10

    bool IsArray() const { return (bool)(unsigned char)(nType >> 31); }
};
struct Fields_1407F59D0
{
    char unk0x00[0x30];
    Field_1407F59D0** ppFields;             // 0x30
    unsigned int nFields;                   // 0x38
};
struct Info_1407F59D0
{
    Fields_1407F59D0* pFields;              // 0x00
};
struct Class_1407F59D0
{
    char unk0x00[0x10];
    Info_1407F59D0* pInfo;                  // 0x10
};

struct RefCounted_1407E9A20;
void sub_00000001407F61D0(char* pObject, RefCounted_1407E9A20** ppItem);   // 0x00000001407F61D0

struct Array_1407E61B0
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
bool sub_00000001407E61B0(Array_1407E61B0* pArray, unsigned int nCount);   // 0x00000001407E61B0

struct ObjectArray_1407F59D0
{
    Object_1407F59D0** ppData;              // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
struct Items_1407F59D0
{
    Object_1407F59D0** ppItems;             // 0x00
    unsigned int nItems;                    // 0x08
};

struct Collector_1407F59D0
{
    void* p00;                              // 0x00
    void* pOwner;                           // 0x08
    char unk0x10[0x18];
    ObjectArray_1407F59D0 tObjects;         // 0x28

    void Collect(Object_1407F59D0* pObject);
    __forceinline void Visit(Object_1407F59D0* const pObject, Object_1407F59D0** const ppItem)
    {
        if (*ppItem)
        {
            sub_00000001407F61D0((char*)pObject, (RefCounted_1407E9A20**)ppItem);
            if (!((*ppItem)->nFlags & 5))
                Collect(*ppItem);
        }
    }
};

// Marks an object as taken and collects it after every object that its members refer to.
// 0x00000001407F59D0
void Collector_1407F59D0::Collect(Object_1407F59D0* pObject)
{
    pObject->nFlags |= 1;
    pObject->pOwner = pOwner;
    Info_1407F59D0* const* const ppInfo = &pObject->GetClass()->pInfo;
    const Fields_1407F59D0* const pFields = (*ppInfo)->pFields;
    const unsigned int nFields = pFields->nFields;
    const Field_1407F59D0* const* ppField = pFields->ppFields;
    for (unsigned int n = 0; n < nFields; ++n)
    {
        const Field_1407F59D0* const pField = ppField[n];
        if ((pField->nType & 0x7FFFFFFF) != 0x13)
            continue;
        char* const pMember = (char*)pObject + pField->nOffset;
        if (pField->IsArray())
        {
            Items_1407F59D0* const pItems = (Items_1407F59D0*)pMember;
            for (unsigned int i = 0; i < pItems->nItems; ++i)
                Visit(pObject, &pItems->ppItems[i]);
        }
        else
            Visit(pObject, (Object_1407F59D0**)pMember);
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
        if (!sub_00000001407E61B0((Array_1407E61B0*)&tObjects, nWanted))
            return;
    }
    Object_1407F59D0** const ppSlot = &tObjects.ppData[nOld];
    tObjects.nSize = nNew;
    if (ppSlot)
        *ppSlot = pObject;
}
