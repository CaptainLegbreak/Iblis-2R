// iblis: std:c++17
// A type-erased value (EnTT meta_any shape): the operation function is its first member, called as
// pfnVtable(nOperation, pAny, pOther); operation 8 fills a type info, 5 returns the stored object's address.
// The type info at +0x20 is the stored type's; this instantiation's own is returned by sub_00000001405452E0.
// Same type: the stored object if its id matches sub_0000000140548300's; otherwise a base found for the type casts it.
struct StringView
{
    const char* szData;
    unsigned long long nLength;
};

struct TypeInfo
{
    unsigned int nIndex;
    unsigned int nId;
    StringView tName;

    TypeInfo() : nIndex(0), nId(0), tName()
    {
    }

    bool operator==(const TypeInfo& tOther) const
    {
        return nId == tOther.nId;
    }
};

struct BaseNode
{
    char pad00[0x18];
    void* (*pfnCast)(void* pObject);
};

struct MetaAny
{
    void* (*pfnVtable)(int nOperation, const MetaAny* pAny, void* pOther);
    char pad08[0x18];
    const TypeInfo* pInfo;
};

const TypeInfo* sub_00000001405452E0();   // 0x00000001405452E0
int sub_0000000140548300();   // 0x0000000140548300
const BaseNode* sub_0000000140548C50(TypeInfo tInfo);   // 0x0000000140548C50

// 0x0000000140548CE0
void* sub_0000000140548CE0(const MetaAny* pAny)
{
    if (pAny->pInfo)
    {
        if (const TypeInfo tType = *sub_00000001405452E0(); *pAny->pInfo == tType)
        {
            TypeInfo tInfo;
            pAny->pfnVtable(8, pAny, &tInfo);
            sub_0000000140548300();
            void* pObject = nullptr;
            if (tInfo.nId == sub_0000000140548300())
            {
                void* (*pfnVtable)(int, const MetaAny*, void*) = pAny->pfnVtable;
                pObject = pfnVtable(5, pAny, nullptr);
            }
            return pObject;
        }
        else if (const BaseNode* pBase = sub_0000000140548C50(tType))
        {
            void* (*pfnCast)(void*) = pBase->pfnCast;
            void* (*pfnVtable)(int, const MetaAny*, void*) = pAny->pfnVtable;
            return pfnCast(pfnVtable(5, pAny, nullptr));
        }
    }

    return nullptr;
}
