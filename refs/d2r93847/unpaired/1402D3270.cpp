// CharacterCreationUtility.cpp (BVT): the environment entry of the character with the given name: looks the
// character's choice up (0x1405FF0B0, a blz::optional<EnvironmentChoice>), asserts it exists (BC_ASSERT with the
// name as the message argument) and returns its entry (0x1405FF010), or null.

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool sub_00000001400D7E70(D2DetailedAssertSite* pSite, const char* szMessage, const char** pszToken);   // 0x00000001400D7E70

using Size = unsigned long long;

struct EnvironmentEntry;

struct EnvironmentChoice
{
    int nIndex;                                        // +0x00
    Size nSlot;                                        // +0x08
};

// blz::optional<EnvironmentChoice>
struct alignas(8) EnvironmentChoiceOptional
{
    unsigned char aStorage[sizeof(EnvironmentChoice)];
    bool bHasValue;                                    // +0x10

    bool has_value() const { return bHasValue; }
    const EnvironmentChoice& operator*() const { return *reinterpret_cast<const EnvironmentChoice*>(aStorage); }
};

EnvironmentChoiceOptional* sub_00000001405FF0B0(EnvironmentChoiceOptional* pResult, const char* szName);   // 0x00000001405FF0B0
EnvironmentEntry* sub_00000001405FF010(EnvironmentChoice tChoice);   // 0x00000001405FF010

// 0x00000001402D3270
EnvironmentEntry* sub_00000001402D3270(const char* szName)
{
    EnvironmentChoiceOptional characterIndex;
    sub_00000001405FF0B0(&characterIndex, szName);
    if (!characterIndex.has_value())
    {
        if ([&](...) -> bool {
#line 196 "D2Client\\src\\Game\\BVT\\CharacterCreationUtility.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__,
                "\"Character with the name %s does not exist\"", "Assertion Failed", "BC_ASSERT: characterIndex.has_value()" };
            return sub_00000001400D7E70(&site, "Character with the name %s does not exist", &szName);
        }())
            __debugbreak();
    }
    if (!characterIndex.has_value())
    {
        return nullptr;
    }
    return sub_00000001405FF010(*characterIndex);
}
