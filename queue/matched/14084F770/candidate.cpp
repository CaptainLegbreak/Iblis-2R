struct Value_14084F600
{
    void* p0;                               // 0x00
    void* p8;                               // 0x08

    Value_14084F600(const Value_14084F600& t) : p0(t.p0), p8(t.p8) {}
};

struct Setting_14084F600
{
    unsigned int nName;                     // 0x00
    Value_14084F600 tValue;                 // 0x08
    unsigned long long n18;                 // 0x18
};

// Settings of a frame, sorted by the hash of their name.
struct SettingList_14084F600
{
    Setting_14084F600* pData;               // 0x00
    unsigned long long nCount;              // 0x08

    Setting_14084F600* LowerBound(unsigned int nName) const
    {
        Setting_14084F600* pFirst = pData;
        Setting_14084F600* pLast = pData + nCount;
        while (pFirst != pLast)
        {
            Setting_14084F600* pMiddle = pFirst + (pLast - pFirst) / 2;
            if (pMiddle->nName < nName) pFirst = pMiddle + 1; else pLast = pMiddle;
        }
        return pFirst;
    }

    const Setting_14084F600* Find(const unsigned int& nName) const
    {
        const Setting_14084F600* pFound = LowerBound(nName); const Setting_14084F600* pEnd = pData + nCount;
        if (pFound == pEnd)
            return pFound;
        return !(nName < pFound->nName) ? pFound : pEnd;
    }
};

struct Frame_14084F600
{
    char _unk0x0000[0x3838];
    SettingList_14084F600 tSettings;        // 0x3838
    Value_14084F600 GetSetting(const unsigned int& nName) const { return tSettings.Find(nName)->tValue; }
};

inline const SettingList_14084F600& List(const Frame_14084F600* p) { return p->tSettings; }
struct Renderer_1408166D0;
struct Context_140816800;
struct Pass_14084F600
{
    void* pRenderer;                        // 0x00
    char _unk0x08[0x18];
    Frame_14084F600* pFrame;                // 0x20

    Value_14084F600 GetSetting(const unsigned int& nName) const
    {
        return pFrame->tSettings.Find(nName)->tValue;
    }
};

struct Instance_14152C930;
struct Camera_14058B180;
struct Batch_1408166D0;
struct Owner_140816800;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
Camera_14058B180* sub_0000000140801D40();   // 0x0000000140801D40
void sub_00000001408166D0(Batch_1408166D0* pBatch, Renderer_1408166D0* pRenderer);   // 0x00000001408166D0
void sub_0000000140816800(Owner_140816800* pOwner, Context_140816800* pContext);   // 0x0000000140816800
struct Handle_14090DBF0;
struct Scene_14090DBF0;
void sub_000000014090DBF0(Handle_14090DBF0* pHandle, Scene_14090DBF0* pScene, unsigned char nState);   // 0x000000014090DBF0
// iblis: differs the last argument is a number, this caller passes 9 and 1, as the Debug build does
extern char g_0000000141C1DD90[];   // 0x0000000141C1DD90

namespace DirectLightShadows
{
void Render(void* pShadows, Pass_14084F600* pPass, Camera_14058B180* pCamera, int nFlags, Value_14084F600 tSetting);   // 0x00000001408EAEE0
}
namespace SpotLightShadows
{
void Render(void* pShadows, Pass_14084F600* pPass, Camera_14058B180* pCamera);   // 0x00000001408EB770
}
namespace OmniShadows
{
void Render(void* pShadows, Pass_14084F600* pPass, Camera_14058B180* pCamera);   // 0x00000001408EDDC0
}

struct Shadows_14084F600
{
    char _unk0x00000[0x12500];
    char aSun[0x270];                       // 0x12500
    char aDirect[0x270];                    // 0x12770
};

struct Step_14084F600
{
    void* p0;                               // 0x00
    Shadows_14084F600* pShadows;            // 0x08
};

struct ShadowsHandle_14084F600
{
    Shadows_14084F600* p;                   // 0x00
};

inline Value_14084F600 GetSetting(const Frame_14084F600* pFrame, unsigned int nName) { return pFrame->tSettings.Find(nName)->tValue; }
inline Value_14084F600 GetSetting(const Pass_14084F600& t, unsigned int nName) { const Frame_14084F600* pFrame = t.pFrame; return pFrame->tSettings.Find(nName)->tValue; }

inline Value_14084F600 Get3(const Pass_14084F600* pPass, const unsigned int& nName)
{
    const Setting_14084F600* p = pPass->pFrame->tSettings.Find(nName);
    return p->tValue;
}
struct Get4_t { const SettingList_14084F600* p; };
inline const Setting_14084F600* FindIn(const SettingList_14084F600* pList, const unsigned int& nName) { return pList->Find(nName); }
inline Value_14084F600 Get4(const Pass_14084F600* pPass, const unsigned int& nName) { return FindIn(&pPass->pFrame->tSettings, nName)->tValue; }
inline Value_14084F600 Get5(const Pass_14084F600* pPass, const unsigned int& nName) { const SettingList_14084F600& t = pPass->pFrame->tSettings; const Setting_14084F600* p = t.Find(nName); return p->tValue; }
inline void Mark(Pass_14084F600* pPass, unsigned char n) { sub_000000014090DBF0((Handle_14090DBF0*)g_0000000141C1DD90, (Scene_14090DBF0*)pPass, n); }
static const unsigned int g_nName = 0xF70BF6C0;
// Render step that draws the shadows of the direct light.
// 0x000000014084F770
void sub_000000014084F770(Step_14084F600* pStep, Pass_14084F600* pPass)
{
    char* const pDirect = pStep->pShadows->aSun;
    sub_00000001407EA880();
    Camera_14058B180* pCamera = sub_0000000140801D40();
    Batch_1408166D0* const pBatch = (Batch_1408166D0*)sub_00000001407EA880();
    sub_00000001408166D0(pBatch, (Renderer_1408166D0*)pPass->pRenderer);
    sub_0000000140816800((Owner_140816800*)sub_00000001407EA880(), (Context_140816800*)pPass->pRenderer);
    Value_14084F600 tSetting = pPass->GetSetting(0xF70BF6C0);
    Mark(pPass, 9);
    DirectLightShadows::Render(pDirect, pPass, pCamera, 0x2000, tSetting);
}
