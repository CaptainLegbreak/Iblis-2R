// Sets a sound emitter's name and play mode; when it is bound to a slot (0 to 64) whose object has a sound component,
// starts the named sound there at the emitter's volume and records it on the object's playback component: the mode as
// 3 (once) or 4 (loop), no handle yet (-1), and the request (kind 3, the slot's channel, the name's FNV-1a hash).

enum class Entity : unsigned int {};

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

struct StringView_1404E1A40
{
    const char* pData;              // 0x00
    unsigned long long nLength;     // 0x08
};

struct SoundRequest_1404E1A40
{
    unsigned char nKind;            // 0x00
    int nChannel;                   // 0x04
    unsigned long long nHash;       // 0x08

    SoundRequest_1404E1A40() {}
};

struct SlotObject_1404E1A40
{
    char aPad000[0xA8];
    Entity nEntity;                 // 0xA8
};

struct Slot_1404E1A40
{
    SlotObject_1404E1A40* pObject;  // 0x000
    char aPad008[0x1D0 - 0x8];
    int nChannel;                   // 0x1D0
    char aPad1D4[0x1E8 - 0x1D4];
};

struct Global_1405F2AE0
{
    char aPad0000[0x7ED8];
    Slot_1404E1A40 aSlots[65];      // 0x7ED8
};
extern Global_1405F2AE0 g_0000000141E16BB0;   // 0x0000000141E16BB0

struct Playback_1404E1A40
{
    char aPad000[0x224];
    int nHandle;                    // 0x224
    SoundRequest_1404E1A40 tRequest;   // 0x228
    int nMode;                      // 0x238
};

struct Registry_140580D80;
struct Registry_140593820;
struct Component_14054D500;
void* sub_00000001406DB100();   // 0x00000001406DB100
Component_14054D500* sub_000000014054D500(Registry_140580D80* pRegistry, Entity nEntity);   // 0x000000014054D500
Playback_1404E1A40* sub_0000000140563A20(Registry_140593820* pRegistry, Entity nEntity);   // 0x0000000140563A20
// iblis: differs the component type spelled with the fields this unit uses
void sub_000000014091EBA0(Component_14054D500* pSound, Entity nEntity, SlotObject_1404E1A40** ppObject,
                          const SoundRequest_1404E1A40* pRequest, float fVolume, float fDelay, bool bFlag);   // 0x000000014091EBA0
unsigned int sub_00000001400DD590(const char* szText, unsigned int nHash);   // 0x00000001400DD590

inline unsigned int Hash_1404E1A40(const char* szText, unsigned int nHash)
{
    return *szText
        ? sub_00000001400DD590(szText + 1, (nHash ^ (unsigned char)((unsigned char)(*szText - 'A') <= 25 ? *szText + 32 : *szText)) * 0x1000193)
        : nHash;
}

struct Emitter_1404E1A40
{
    char aPad000[0xD58];
    String_140035890 tName;         // 0xD58
    float fVolume;                  // 0xD80
    char aPadD84[0xE48 - 0xD84];
    int nMode;                      // 0xE48
    char aPadE4C[0xE50 - 0xE4C];
    int nSlot;                      // 0xE50
    char aPadE54[0xE94 - 0xE54];
    int nState;                     // 0xE94

    void sub_00000001404E1A40(const StringView_1404E1A40& tView, int nNewMode);
};

// 0x00000001404E1A40
void Emitter_1404E1A40::sub_00000001404E1A40(const StringView_1404E1A40& tView, int nNewMode)
{
    tName.assign(tView.pData, tView.nLength);
    nMode = nNewMode;
    if (nSlot == -1 || nState != 3)
        return;
    const float fCurrentVolume = fVolume;
    if ((unsigned int)nSlot > 0x40)
        return;
    const long long i = nSlot;
    if (!g_0000000141E16BB0.aSlots[i].pObject)
        return;
    const Entity nEntity = g_0000000141E16BB0.aSlots[i].pObject->nEntity;
    void* pRegistry = sub_00000001406DB100();
    Component_14054D500* pSound = sub_000000014054D500((Registry_140580D80*)pRegistry, nEntity);
    if (!pSound)
        return;
    SoundRequest_1404E1A40 tRequest;
    tRequest.nKind = 3;
    tRequest.nChannel = g_0000000141E16BB0.aSlots[i].nChannel;
    tRequest.nHash = Hash_1404E1A40(tName.pData, 0x811C9DC5);
    sub_000000014091EBA0(pSound, nEntity, &g_0000000141E16BB0.aSlots[i].pObject, &tRequest, fCurrentVolume, 0.0f, false);
    Playback_1404E1A40* pPlayback = sub_0000000140563A20((Registry_140593820*)pRegistry, nEntity);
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
