// A shader parameter as the material's parameter table hands it out.
struct ParameterValue_1409AB770
{
    unsigned long long n00;                 // 0x00
    const void* pData;                      // 0x08
};

#pragma pack(push, 4)
struct MaterialParameters_1409AB770
{
    char unk0x00[0x1C];
    const void* pBegin;                     // 0x1C
    const void* pEnd;                       // 0x24
};
#pragma pack(pop)

struct MaterialState_1409AB770
{
    char unk0x00[0x1AF4];
    float flPrimaryAlphaThreshold;          // 0x1AF4
    float flSecondaryAlphaThreshold;        // 0x1AF8
    float flMaterialThreshold;              // 0x1AFC
    float flEmissiveIntensity;              // 0x1B00
    void SetEmissive(float fl) { flEmissiveIntensity = fl; }
};

bool sub_0000000140E0FB10(const void* pBegin, const void* pEnd, const char* szName, ParameterValue_1409AB770* pValue);   // 0x0000000140E0FB10

static inline float GetFloat(const MaterialParameters_1409AB770* pParameters, const char* szName, float flDefault)
{
    ParameterValue_1409AB770 tValue;
    if (sub_0000000140E0FB10(pParameters->pBegin, pParameters->pEnd, szName, &tValue))
        return *(const float*)tValue.pData;
    return flDefault;
}

static inline bool GetBool(const MaterialParameters_1409AB770* pParameters, const char* szName, bool bDefault)
{
    ParameterValue_1409AB770 tValue;
    if (sub_0000000140E0FB10(pParameters->pBegin, pParameters->pEnd, szName, &tValue))
        return *(const bool*)tValue.pData;
    return bDefault;
}

// Reads the emissive intensity and the enabled alpha and material thresholds from the material's parameters.
// 0x00000001409AB770
void sub_00000001409AB770(MaterialState_1409AB770* pState, const MaterialParameters_1409AB770* pParameters)
{
    pState->SetEmissive(GetFloat(pParameters, "EmissiveIntensity", pState->flEmissiveIntensity));
    if (GetBool(pParameters, "PrimaryAlphaThresholdEnabled", false))
        pState->flPrimaryAlphaThreshold = GetFloat(pParameters, "PrimaryAlphaThreshold", pState->flPrimaryAlphaThreshold);
    if (GetBool(pParameters, "SecondaryAlphaThresholdEnabled", false))
        pState->flSecondaryAlphaThreshold = GetFloat(pParameters, "SecondaryAlphaThreshold", pState->flSecondaryAlphaThreshold);
    if (GetBool(pParameters, "MaterialThresholdEnabled", false))
        pState->flMaterialThreshold = GetFloat(pParameters, "MaterialThreshold", pState->flMaterialThreshold);
}
