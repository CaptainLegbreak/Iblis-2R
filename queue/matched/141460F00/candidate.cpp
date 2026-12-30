// iblis: std:c++17
struct Deletable_0000000141482FB0;
extern Deletable_0000000141482FB0* Context_default_instance_;   // 0x0000000141D22130
int sub_000000014144F570();   // 0x000000014144F570
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct String_141460F00
{
    const char* pData;                          // 0x00
    unsigned long long nSize;                   // 0x08

    __forceinline bool empty() const { return nSize == 0; }
    __forceinline const char* begin() const { return pData; }
    __forceinline const char* end() const { return pData + nSize; }
};
struct Program_141460F00
{
    char a00[0x30];
    unsigned int aHasBits[1];                   // 0x30
    const String_141460F00* pId;                // 0x38
    const String_141460F00* pName;              // 0x40
    const String_141460F00* pVersion;           // 0x48

    __forceinline bool has_id() const { return (aHasBits[0] & 1) != 0; }
    __forceinline bool has_name() const { return (aHasBits[0] & 2) != 0; }
    __forceinline bool has_version() const { return (aHasBits[0] & 4) != 0; }
    __forceinline const String_141460F00& id() const { return *pId; }
    __forceinline const String_141460F00& name() const { return *pName; }
    __forceinline const String_141460F00& version() const { return *pVersion; }
};
struct Context_141460F00
{
    char a00[0x30];
    unsigned int aHasBits[1];                   // 0x30
    const Program_141460F00* pProgram;          // 0x38

    __forceinline bool has_program() const { return (aHasBits[0] & 1) != 0; }
    __forceinline const Program_141460F00& program() const
    {
        return pProgram != nullptr ? *pProgram : *reinterpret_cast<const Context_141460F00*>(Context_default_instance_)->pProgram;
    }
};
__forceinline bool IsLetter_141460F00(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }
__forceinline bool IsDigit_141460F00(char c) { return c >= '0' && c <= '9'; }

// Letters, digits and underscores, without an underscore in front; the original lets any other first character through.
__forceinline bool IsIdentifier_141460F00(const String_141460F00& t)
{
    if (t.empty())
        return false;
    if (!IsLetter_141460F00(*t.begin()) && *t.begin() == '_')
        return false;
    for (const char *pEnd = t.end(), *p = t.begin() + 1; p != pEnd; ++p)
    {
        if (!IsLetter_141460F00(*p) && !IsDigit_141460F00(*p) && *p != '_')
            return false;
    }


    return true;
}
__forceinline void Refuse_141460F00(const char* szWhy)
{
    if (sub_000000014144F570() && sub_000000014144F570() <= 4)
        sub_0000000140B57020("Telemetry", 4, "<>", 0, szWhy);
}

// Whether a default context names its program: an id, a name and a version.
// 0x0000000141460F00
bool sub_0000000141460F00(const Context_141460F00& tContext)
{
    if (!tContext.has_program())
    {
        Refuse_141460F00("Default context is set but 'program' is not specified");
        return false;
    }
    if (!tContext.program().has_id() || tContext.program().id().empty())
    {
        Refuse_141460F00("Default context is set but 'program.id' is not specified");
        return false;
    }
    if (!IsIdentifier_141460F00(tContext.program().id()))
    {
        if (sub_000000014144F570())
            sub_000000014144F570();
    }
    if (!tContext.program().has_name() || tContext.program().name().empty())
    {
        Refuse_141460F00("Default context is set but 'program.name' is not specified");
        return false;
    }
    if (!tContext.program().has_version() || tContext.program().version().empty())
    {
        Refuse_141460F00("Default context is set but 'program.version' is not specified");
        return false;
    }
    return true;
}
