// iblis: std:c++17
struct JsonValue
{
    union { int nInt; unsigned long long nData; };   // 0x00
    unsigned short an08[3];                 // 0x08
    unsigned short nFlags;                  // 0x0E

    __forceinline JsonValue* Begin() const { return reinterpret_cast<JsonValue*>(*reinterpret_cast<const unsigned long long*>(an08) & 0xFFFFFFFFFFFFull); }
    __forceinline JsonValue* End() const { return Begin() + *reinterpret_cast<const unsigned int*>(this); }

    __forceinline int GetInt() const { return nInt; }
    __forceinline bool IsInt() const { return (nFlags >> 5) & 1; }
};
struct JsonMember
{
    JsonValue name;                         // 0x00
    JsonValue value;                        // 0x10
};
struct JsonObject
{
    unsigned int nSize;                     // 0x00
    unsigned int nCapacity;                 // 0x04
    unsigned long long nMembers;            // 0x08
};
JsonMember** FindMember(JsonObject* pObject, JsonMember** ppOut, const void* szName);   // 0x0000000140069470
// iblis: differs the member function with the address of its result written out
struct It
{
    JsonMember* p;

    It() {}
    It(JsonMember* q) : p(q) {}
    It(const It& o) : p(o.p) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(It o) const { return p != o.p; }
    JsonMember* operator->() const { return p; }
};
static __forceinline It Find(JsonObject* pObject, const char* szName)
{
    It tOut;
    return It(*reinterpret_cast<It*>(FindMember(pObject, &tOut.p, szName)));
}
static __forceinline It MemberEnd(JsonObject* pObject) { return It(reinterpret_cast<JsonMember*>(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nSize); }
static __forceinline int ReadInt(JsonObject* pObject, const char* szName)
{
    It t = Find(pObject, szName);
    if (t == MemberEnd(pObject))
        return 0;
    return t->value.IsInt() ? t->value.nInt : 0;
}
static __forceinline bool ReadBool(JsonObject* pObject, const char* szName)
{
    const It t = Find(pObject, szName);
    if (t != MemberEnd(pObject))
        return t->value.nFlags == 10;
    return false;
}
static __forceinline It FindAt(JsonObject* pObject, const char* szName, It& tOut) { return It(*reinterpret_cast<It*>(FindMember(pObject, &tOut.p, szName))); }
struct ValueRef
{
    JsonValue* pValue;                      // 0x00
};
struct Object_14006A120;
void sub_000000014006A120(Object_14006A120* pObject);   // 0x000000014006A120
void Clear(void* pObject);   // 0x0000000140069EC0
struct Pool_140069180;
Pool_140069180* sub_0000000140069180(Pool_140069180* pPool);   // 0x0000000140069180
struct Object_00000001407C68F0;
bool sub_00000001407C8A30(Object_00000001407C68F0* pObject, void* p2, void* p3, void* p4);   // 0x00000001407C8A30
// A JSON document.
struct JsonDocument
{
    JsonObject tRoot;                       // 0x00
    char unk0x10[0x10];
    char aAllocator[0x38];                  // 0x20

    __forceinline JsonDocument() { sub_0000000140069180(reinterpret_cast<Pool_140069180*>(this)); }
    __forceinline ~JsonDocument()
    {
        Clear(this);
        sub_000000014006A120(reinterpret_cast<Object_14006A120*>(aAllocator));
    }
};
struct VfxRules;
extern VfxRules g_0000000141A85B10;   // 0x0000000141A85B10
extern VfxRules g_0000000141A85C30;   // 0x0000000141A85C30
extern VfxRules g_0000000141A859F0;   // 0x0000000141A859F0
extern VfxRules g_0000000141A85DA0;   // 0x0000000141A85DA0
extern char g_0000000141E270C0[3744];   // 0x0000000141E270C0
extern char g_0000000141E27F60[3744];   // 0x0000000141E27F60
struct Array_00000001404DF240
{
    void* pData;                            // 0x00
};
extern Array_00000001404DF240 g_0000000141E270A8;   // 0x0000000141E270A8
void sub_00000001404DF240(Array_00000001404DF240* pArray);   // 0x00000001404DF240
void sub_0000000140605BA0(VfxRules* pRules, ValueRef* pValue);   // 0x0000000140605BA0
void sub_0000000140609700(JsonValue* pUnused, ValueRef* pValue, char* pTable);   // 0x0000000140609700
struct BackInserter_14060B240 { Array_00000001404DF240* pArray; };
BackInserter_14060B240* sub_000000014060B240(BackInserter_14060B240* pResult, const JsonValue* pFirst, const JsonValue* pLast, Array_00000001404DF240* pArray, int nUnused);   // 0x000000014060B240
// iblis: differs the entries, the array and the empty callable (written as 0) are under the types this unit names
void sub_000000014060AFB0(Array_00000001404DF240* pArray);   // 0x000000014060AFB0
struct FileSource
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
};
struct Loader_140609460
{
    FileSource* pSource;                    // 0x00
};

// Loads which effects an attack shows: for an attempt, a hit and a miss, with and without blood, and on which bones.
// 0x0000000140609460
void sub_0000000140609460(void** p_ppPath, Loader_140609460* pLoader)
{
    void** ppPath = p_ppPath;
    JsonDocument tDocument;
    void* const pPath = *ppPath;
    void* const p10 = pLoader->pSource->p10;
    void* const p08 = pLoader->pSource->p08;
    if (!sub_00000001407C8A30(reinterpret_cast<Object_00000001407C68F0*>(&tDocument), p08, p10, pPath))
        return;
    It tFound;
    ValueRef& tValue = reinterpret_cast<ValueRef&>(tFound);
    {
        const It t = FindAt(&tDocument.tRoot, "attackAttemptVfxBlood", tFound);
        if (t != MemberEnd(&tDocument.tRoot))
        {
            JsonValue* const pMember = &t.p->value;
            tValue.pValue = pMember;
            sub_0000000140605BA0(&g_0000000141A85B10, &tValue);
        }
    }
    {
        const It t = FindAt(&tDocument.tRoot, "attackSuccessVfxBlood", tFound);
        if (t != MemberEnd(&tDocument.tRoot))
        {
            JsonValue* const pMember = &t.p->value;
            tValue.pValue = pMember;
            sub_0000000140605BA0(&g_0000000141A85C30, &tValue);
        }
    }
    {
        const It t = FindAt(&tDocument.tRoot, "attackFailVfxBlood", tFound);
        if (t != MemberEnd(&tDocument.tRoot))
        {
            JsonValue* const pMember = &t.p->value;
            tValue.pValue = pMember;
            sub_0000000140609700(pMember, &tValue, g_0000000141E270C0);
        }
    }
    {
        const It t = FindAt(&tDocument.tRoot, "attackAttemptVfxNoBlood", tFound);
        if (t != MemberEnd(&tDocument.tRoot))
        {
            JsonValue* const pMember = &t.p->value;
            tValue.pValue = pMember;
            sub_0000000140605BA0(&g_0000000141A859F0, &tValue);
        }
    }
    {
        const It t = FindAt(&tDocument.tRoot, "attackSuccessVfxNoBlood", tFound);
        if (t != MemberEnd(&tDocument.tRoot))
        {
            JsonValue* const pMember = &t.p->value;
            tValue.pValue = pMember;
            sub_0000000140605BA0(&g_0000000141A85DA0, &tValue);
        }
    }
    {
        const It t = FindAt(&tDocument.tRoot, "attackFailVfxNoBlood", tFound);
        if (t != MemberEnd(&tDocument.tRoot))
        {
            JsonValue* const pMember = &t.p->value;
            tValue.pValue = pMember;
            sub_0000000140609700(pMember, &tValue, g_0000000141E27F60);
        }
    }
    sub_00000001404DF240(&g_0000000141E270A8);
    It t = FindAt(&tDocument.tRoot, "defaultVfxBones", tFound);
    if (!(t == MemberEnd(&tDocument.tRoot)))
    {
        const JsonValue& tBones = t->value;
        sub_000000014060B240(reinterpret_cast<BackInserter_14060B240*>(&tFound), tBones.Begin(), tBones.End(), &g_0000000141E270A8, 0);
    }
    else
    {
        sub_000000014060AFB0(&g_0000000141E270A8);
    }
}
