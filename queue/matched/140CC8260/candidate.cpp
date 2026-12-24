// iblis: std:c++17
#include <string.h>
unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Event_140C4F430
{
    unsigned long long nManager;            // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bFlag;                             // 0x18: nothing attached
};

struct Manager_140C4F430
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140C4F430* pMessage);
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

// The compiler folds the first FNV-1a step for literal event names.
inline unsigned long long HashName(const char* pName)
{
    return sub_000000014005FAB0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140C4F430* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140C4F430*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator_415AEB00*>((char*)&g_0000000141998D18)->Free(pMessage->pData);
}

struct Object_00000001405F7C10;
struct Entry_00000001405F7C10;
Entry_00000001405F7C10* sub_00000001405F7C10(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10
struct EnumType_0000000140122310;
EnumType_0000000140122310* sub_0000000140653DF0();   // 0x0000000140653DF0

struct Type_140CC8260
{
    char unk0x00[0x10];
    const Type_140CC8260* pBase;            // 0x10
};
struct Widget_140CC8260
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Update();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual const Type_140CC8260* GetType();

    char unk0x08[0x50 - 0x08];
    bool bActive;                           // 0x50
    char unk0x51[7];
    struct Children
    {
        Widget_140CC8260** ppData;          // 0x00
        unsigned long long nSize;           // 0x08
        Widget_140CC8260** begin() const { return ppData; }
        Widget_140CC8260** end() const { return ppData + nSize; }
    } tChildren;                            // 0x58
};
struct Movie_140CC8260 : Widget_140CC8260
{
    char unk0x68[0x90 - 0x68];
    bool bPlaying;                          // 0x90
};
struct PlayLooped_140CC8260
{
    char szMovie[0x104] = {};                  // 0x000
    char szSound[0x104] = {};                  // 0x104
};

inline void CopyText_140CC8260(char* pTo, const char* pFrom, unsigned long long nLength)
{
    memcpy(pTo, pFrom, nLength);
    pTo[nLength] = 0;
}

inline bool IsA_140CC8260(const Type_140CC8260* pType, const Type_140CC8260* pWanted)
{
    for (; pType; pType = pType->pBase)
        if (pType == pWanted)
            return true;
    return false;
}

// Keeps the credits' background movie running, then updates the children that are active.
// 0x0000000140CC8260
void sub_0000000140CC8260(Widget_140CC8260* pThis)
{
    Widget_140CC8260* const pFound = (Widget_140CC8260*)sub_00000001405F7C10((Object_00000001405F7C10*)pThis, "CreditsBackground");
    if (pFound)
    {
        const Type_140CC8260* const pWanted = (const Type_140CC8260*)sub_0000000140653DF0();
        if (IsA_140CC8260(pFound->GetType(), pWanted) && !((Movie_140CC8260*)pFound)->bPlaying)
        {
            PlayLooped_140CC8260 tPlay;
            CopyText_140CC8260(tPlay.szMovie, "data/hd/global/video/creditsloop.webm", 37);
            auto nAction = HashName("PlayLooped");
            auto nTarget = HashName("MoviePlayerMessage");
            Event_140C4F430 tEvent;
            tEvent.pData = nullptr;
            tEvent.nManager = nTarget;
            tEvent.nEvent = nAction;
            tEvent.bFlag = false;
            sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), &tPlay, sizeof(tPlay));
            Send(&tEvent);
        }
    }
    if (pThis->bActive)
    {
        for (Widget_140CC8260* pChild : pThis->tChildren)
            if (pChild->bActive)
                pChild->Update();
    }
}
