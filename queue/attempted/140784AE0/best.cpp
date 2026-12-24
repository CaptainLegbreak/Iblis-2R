// iblis: std:c++17
// Resolves the object references of a loaded set: every field of type 0x13 (an intrusive reference, or an array of
// them when the type's high bit is set) holds a 1-based index into the set until now; it becomes the counted
// reference to that object. Returns false when an index is past the end of the set (a single reference is then left
// null for the rest).
#include <atomic>

struct Counted_140784AE0
{
    virtual void Slot0();
    virtual void Destroy();                 // 0x08
    std::atomic<int> nRefs;                 // 0x08
};

struct Ref_140784AE0
{
    Counted_140784AE0* p;                   // 0x00

    Ref_140784AE0& operator=(Counted_140784AE0* pNew)
    {
        if (pNew != p)
        {
            if (pNew)
                ++pNew->nRefs;
            Counted_140784AE0* pOld = p;
            p = pNew;
            if (pOld && pOld->nRefs-- == 1)
                pOld->Destroy();
        }
        return *this;
    }
};

struct RefArray_140784AE0
{
    Ref_140784AE0* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
};

struct Field_140784AE0
{
    char unk0x00[8];
    unsigned int nKind : 31;                // 0x08
    unsigned int bArray : 1;
    char unk0x0C[4];
    unsigned int nOffset;                   // 0x10
};

struct Class_140784AE0
{
    char unk0x00[0x30];
    Field_140784AE0** ppFields;             // 0x30
    unsigned int nFields;                   // 0x38
};

struct TypeInfo_140784AE0
{
    char unk0x00[0x10];
    Class_140784AE0** ppClass;              // 0x10
};

struct Object_140784AE0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual TypeInfo_140784AE0* GetType();  // 0x20
};

struct Set_140784AE0
{
    Object_140784AE0** ppObjects;           // 0x00
    unsigned int nCount;                    // 0x08
};

// 0x0000000140784AE0
bool sub_0000000140784AE0(Set_140784AE0* pSet)
{
    bool bOk = true;
    for (unsigned int i = 0; i < pSet->nCount; ++i)
    {
        Object_140784AE0* pObject = pSet->ppObjects[i];
        if (!pObject)
            continue;
        Class_140784AE0* pClass = *pObject->GetType()->ppClass;
        const unsigned int nFields = pClass->nFields;
        Field_140784AE0** ppFields = pClass->ppFields;
        for (unsigned int k = 0; k < nFields; ++k)
        {
            const Field_140784AE0* pField = ppFields[k];
            if (pField->nKind != 0x13)
                continue;
            char* pSlot = (char*)pObject + pField->nOffset;
            const bool bArray = pField->bArray;
            if (bArray)
            {
                RefArray_140784AE0* pArray = (RefArray_140784AE0*)pSlot;
                for (unsigned int j = 0; j < pArray->nCount; ++j)
                {
                    Ref_140784AE0* pRef = &pArray->pData[j];
                    const unsigned int nIndex = *(unsigned int*)pRef;
                    *(unsigned int*)pRef = 0;
                    if (nIndex <= pSet->nCount)
                    {
                        if (nIndex)
                            *pRef = (Counted_140784AE0*)pSet->ppObjects[nIndex - 1];
                    }
                    else
                        bOk = false;
                }
            }
            else
            {
                Ref_140784AE0* pRef = (Ref_140784AE0*)pSlot;
                const unsigned int nIndex = *(unsigned int*)pRef;
                *(unsigned int*)pRef = 0;
                if (nIndex <= pSet->nCount)
                {
                    if (bOk && nIndex)
                        *pRef = (Counted_140784AE0*)pSet->ppObjects[nIndex - 1];
                }
                else
                    bOk = false;
            }
        }
    }
    return bOk;
}
