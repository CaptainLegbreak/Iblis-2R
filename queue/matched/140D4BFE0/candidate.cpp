// iblis: std:c++17
#include <string.h>
unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Event_140CCA320
{
    unsigned long long nManager;            // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bFlag;                             // 0x18: nothing attached
};

struct Manager_140CCA320
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140CCA320* pMessage);
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

// The compiler folds the first FNV-1a step for literal event names.
inline unsigned long long HashName(const char* pName)
{
    return sub_00000001400649B0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140CCA320* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140CCA320*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator_415AEB00*>((char*)&g_0000000141A87F18)->Free(pMessage->pData);
}

struct Object_0000000140667550;
struct Entry_0000000140667550;
Entry_0000000140667550* sub_0000000140667550(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550
struct EnumType_000000014014D5A0;
EnumType_000000014014D5A0* sub_00000001406C36D0();   // 0x00000001406C36D0

struct Type_140D4BFE0
{
    char unk0x00[0x10];
    const Type_140D4BFE0* pBase;            // 0x10
};
struct Widget_140D4BFE0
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
    virtual const Type_140D4BFE0* GetType();

    char unk0x08[0x50 - 0x08];
    bool bActive;                           // 0x50
    char unk0x51[7];
    struct Children
    {
        Widget_140D4BFE0** ppData;          // 0x00
        unsigned long long nSize;           // 0x08
        Widget_140D4BFE0** begin() const { return ppData; }
        Widget_140D4BFE0** end() const { return ppData + nSize; }
    } tChildren;                            // 0x58
};
struct Movie_140D4BFE0 : Widget_140D4BFE0
{
    char unk0x68[0x90 - 0x68];
    bool bPlaying;                          // 0x90
};
struct PlayLooped_140D4BFE0
{
    char szMovie[0x104] = {};                  // 0x000
    char szSound[0x104] = {};                  // 0x104
};

inline void CopyText_140D4BFE0(char* pTo, const char* pFrom, unsigned long long nLength)
{
    memcpy(pTo, pFrom, nLength);
    pTo[nLength] = 0;
}

inline bool IsA_140D4BFE0(const Type_140D4BFE0* pType, const Type_140D4BFE0* pWanted)
{
    for (; pType; pType = pType->pBase)
        if (pType == pWanted)
            return true;
    return false;
}

// Keeps the credits' background movie running, then updates the children that are active.
// 0x0000000140D4BFE0
void sub_0000000140D4BFE0(Widget_140D4BFE0* pThis)
{
    Widget_140D4BFE0* const pFound = (Widget_140D4BFE0*)sub_0000000140667550((Object_0000000140667550*)pThis, "CreditsBackground");
    if (pFound)
    {
        const Type_140D4BFE0* const pWanted = (const Type_140D4BFE0*)sub_00000001406C36D0();
        if (IsA_140D4BFE0(pFound->GetType(), pWanted) && !((Movie_140D4BFE0*)pFound)->bPlaying)
        {
            PlayLooped_140D4BFE0 tPlay;
            CopyText_140D4BFE0(tPlay.szMovie, "data/hd/global/video/creditsloop.webm", 37);
            auto nAction = HashName("PlayLooped");
            auto nTarget = HashName("MoviePlayerMessage");
            Event_140CCA320 tEvent;
            tEvent.pData = nullptr;
            tEvent.nManager = nTarget;
            tEvent.nEvent = nAction;
            tEvent.bFlag = false;
            sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), &tPlay, sizeof(tPlay));
            Send(&tEvent);
        }
    }
    if (pThis->bActive)
    {
        for (Widget_140D4BFE0* pChild : pThis->tChildren)
            if (pChild->bActive)
                pChild->Update();
    }
}
