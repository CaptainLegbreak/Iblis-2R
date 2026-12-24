// Sets a sound emitter's name and play mode; when it is bound to a slot (0 to 64) whose object has a sound component,
// starts the named sound there at the emitter's volume and records it on the object's playback component: the mode as
// 3 (once) or 4 (loop), no handle yet (-1), and the request (kind 3, the slot's channel, the name's FNV-1a hash).

enum class Entity : unsigned int {};

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

struct StringView_140495260
{
    const char* pData;              // 0x00
    unsigned long long nLength;     // 0x08
};

struct SoundRequest_140495260
{
    unsigned char nKind;            // 0x00
    int nChannel;                   // 0x04
    unsigned long long nHash;       // 0x08

    SoundRequest_140495260() {}
};

struct SlotObject_140495260
{
    char aPad000[0xA8];
    Entity nEntity;                 // 0xA8
};

struct Slot_140495260
{
    SlotObject_140495260* pObject;  // 0x000
    char aPad008[0x1D0 - 0x8];
    int nChannel;                   // 0x1D0
    char aPad1D4[0x1E8 - 0x1D4];
};

struct Global_140583CC0
{
    char aPad0000[0x7ED8];
    Slot_140495260 aSlots[65];      // 0x7ED8
};
extern Global_140583CC0 g_0000000141D27930;   // 0x0000000141D27930

struct Playback_140495260
{
    char aPad000[0x224];
    int nHandle;                    // 0x224
    SoundRequest_140495260 tRequest;   // 0x228
    int nMode;                      // 0x238
};

struct Registry_140512370;
struct Registry_140524E90;
struct Component_1404DEC50;
void* sub_000000014066B4D0();   // 0x000000014066B4D0
Component_1404DEC50* sub_00000001404DEC50(Registry_140512370* pRegistry, Entity nEntity);   // 0x00000001404DEC50
Playback_140495260* sub_00000001404F4FD0(Registry_140524E90* pRegistry, Entity nEntity);   // 0x00000001404F4FD0
// iblis: differs the component type spelled with the fields this unit uses
void sub_00000001408AD5B0(Component_1404DEC50* pSound, Entity nEntity, SlotObject_140495260** ppObject,
                          const SoundRequest_140495260* pRequest, float fVolume, float fDelay, bool bFlag);   // 0x00000001408AD5B0
unsigned int sub_00000001400C5D90(const char* szText, unsigned int nHash);   // 0x00000001400C5D90

inline unsigned int Hash_140495260(const char* szText, unsigned int nHash)
{
    return *szText
        ? sub_00000001400C5D90(szText + 1, (nHash ^ (unsigned char)((unsigned char)(*szText - 'A') <= 25 ? *szText + 32 : *szText)) * 0x1000193)
        : nHash;
}

struct Emitter_140495260
{
    char aPad000[0xD58];
    String_1400357E0 tName;         // 0xD58
    float fVolume;                  // 0xD80
    char aPadD84[0xE48 - 0xD84];
    int nMode;                      // 0xE48
    char aPadE4C[0xE50 - 0xE4C];
    int nSlot;                      // 0xE50
    char aPadE54[0xE94 - 0xE54];
    int nState;                     // 0xE94

    void sub_0000000140495260(const StringView_140495260& tView, int nNewMode);
};

// 0x0000000140495260
void Emitter_140495260::sub_0000000140495260(const StringView_140495260& tView, int nNewMode)
{
    tName.assign(tView.pData, tView.nLength);
    nMode = nNewMode;
    if (nSlot == -1 || nState != 3)
        return;
    const float fCurrentVolume = fVolume;
    if ((unsigned int)nSlot > 0x40)
        return;
    const long long i = nSlot;
    if (!g_0000000141D27930.aSlots[i].pObject)
        return;
    const Entity nEntity = g_0000000141D27930.aSlots[i].pObject->nEntity;
    void* pRegistry = sub_000000014066B4D0();
    Component_1404DEC50* pSound = sub_00000001404DEC50((Registry_140512370*)pRegistry, nEntity);
    if (!pSound)
        return;
    SoundRequest_140495260 tRequest;
    tRequest.nKind = 3;
    tRequest.nChannel = g_0000000141D27930.aSlots[i].nChannel;
    tRequest.nHash = Hash_140495260(tName.pData, 0x811C9DC5);
    sub_00000001408AD5B0(pSound, nEntity, &g_0000000141D27930.aSlots[i].pObject, &tRequest, fCurrentVolume, 0.0f, false);
    Playback_140495260* pPlayback = sub_00000001404F4FD0((Registry_140524E90*)pRegistry, nEntity);
    if (!pPlayback)
        return;
    int nPlayMode = 0;
    if (nNewMode == 1)
        nPlayMode = 3;
    else if (nNewMode == 2)
        nPlayMode = 4;
    pPlayback->nMode = nPlayMode;
    pPlayback->tRequest = tRequest;
    pPlayback->nHandle = -1;
}
