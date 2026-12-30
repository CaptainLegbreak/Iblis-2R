struct It;
struct JsonValue
{
    union { int nInt; unsigned long long nData; };   // 0x00
    unsigned short an08[3];                 // 0x08
    unsigned short nFlags;                  // 0x0E

    unsigned long long Pointer() const { return *reinterpret_cast<const unsigned long long*>(an08) & 0xFFFFFFFFFFFFull; }
    unsigned int Size() const { return *reinterpret_cast<const unsigned int*>(this); }
    It MemberBegin() const;
    It MemberEnd() const;
    bool IsString() const { return (nFlags & 0x400) != 0; }
    bool IsObject() const { return nFlags == 3; }
    const char* GetString() const { return (nFlags & 0x1000) ? reinterpret_cast<const char*>(this) : reinterpret_cast<const char*>(Pointer()); }
};
struct JsonMember
{
    JsonValue name;                         // 0x00
    JsonValue value;                        // 0x10
};
struct CIt;
// The library's iterator over the members of an object, and the constant one that comparisons take.
struct It
{
    JsonMember* p;

    It(JsonMember* q) : p(q) {}
    bool operator!=(const CIt& o) const;
    It& operator++() { ++p; return *this; }
    JsonMember* operator->() const { return p; }
};
struct CIt
{
    const JsonMember* p;

    CIt(const It& o) : p(o.p) {}
    bool operator!=(const CIt& o) const { return p != o.p; }
};
inline bool It::operator!=(const CIt& o) const { return p != o.p; }
inline It JsonValue::MemberBegin() const { return It(reinterpret_cast<JsonMember*>(Pointer())); }
inline It JsonValue::MemberEnd() const { return It(reinterpret_cast<JsonMember*>(Pointer()) + Size()); }
struct ValueRef
{
    JsonValue* pValue;                      // 0x00
};
struct VfxRules
{
    char a000[0x120];
};
void sub_0000000140596CD0(VfxRules* pRules, ValueRef* pValue);   // 0x0000000140596CD0

extern const char* const g_0000000141574770[13];   // 0x0000000141574770

inline int Tag(const char* p)
{
    return (p[3] << 24) | (p[2] << 16) | (p[1] << 8) | p[0];
}
// -1 for the end of the list.
static int Pick(int n) { return n == 13 ? -1 : n; }
// The number of a language by its name, or -1.
inline int FindLanguage(const char* szName)
{
    int n = 0;
    while (n < 13)
    {
        if (g_0000000141574770[n] && Tag(g_0000000141574770[n]) == Tag(szName))
            break;
        ++n;
    }
    return Pick(n);
}

// Reads the rules that a value holds for each language into the languages' table.
// 0x000000014059A850
void sub_000000014059A850(ValueRef tValue, ValueRef* pValue, char* pTable)
{
    for (It p = pValue->pValue->MemberBegin(); p != pValue->pValue->MemberEnd(); ++p)
    {
        if (p->name.IsString() && p->value.IsObject())
        {
            const int nLanguage = FindLanguage(p->name.GetString());
            if (nLanguage >= 0 && (unsigned int)nLanguage < 13)
            {
                tValue.pValue = &p->value;
                sub_0000000140596CD0(reinterpret_cast<VfxRules*>(pTable) + nLanguage, &tValue);
            }
        }
    }
}
