// A video panel opens: finds the picture and sound files by the video's name and tells the movie player to start them.
struct IAllocator_00000001415B6610
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x00000001400649B0
inline unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_00000001400649B0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
inline unsigned long long HashName(const char* szName)
{
    return sub_00000001400649B0(szName, 0xCBF29CE484222325ull);
}
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct Event_140D3AD80
{
    unsigned long long nManager;            // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bOwned;                            // 0x18
};
struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140D3AD80* pEvent);
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

inline void Send(Event_140D3AD80* pEvent)
{
    if (g_0000000141EF6910)
        g_0000000141EF6910->Send(pEvent);
    if (pEvent->pData)
        (&g_0000000141A87F18)->Free(pEvent->pData);
}
struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void OnActivate();              // slot 6
    virtual void OnDeactivate();            // slot 7

    char pad8[0x50 - 8];
    bool active;                            // 0x50
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60

    Widget** begin() { return ppChildren; }
    Widget** end() { return ppChildren + nChildren; }
};
struct Panel_140D3AD80 : Widget
{
    char pad68[0x168 - 0x68];
    const char* szVideo;                    // 0x168
    char pad170[0x188 - 0x170];
    int nState;                             // 0x188
};
struct Movie_140D3AD80
{
    char szPicture[0x104];                  // 0x000
    char szSound[0x104];                    // 0x104
};
bool sub_00000001400BD230(bool bFlag);   // 0x00000001400BD230
void sub_000000014007A9E0(bool bOn);   // 0x000000014007A9E0
Widget* sub_0000000140D3B820();   // 0x0000000140D3B820
int sub_000000014014E1E0(char* szBuffer, const char* szFormat, ...);   // 0x000000014014E1E0
extern int g_0000000141E16BB4;   // 0x0000000141E16BB4
extern bool g_0000000141F64C14;   // 0x0000000141F64C14

// 0x0000000140D3AD80
void sub_0000000140D3AD80(Panel_140D3AD80* pPanel)
{
    g_0000000141E16BB4 = 1;
    if (sub_00000001400BD230(false))
        sub_000000014007A9E0(true);
    if (!sub_0000000140D3B820() || !g_0000000141F64C14)
    {
        pPanel->nState = 0;
        Movie_140D3AD80 tMovie = {};
        const char* szVideo = pPanel->szVideo;
        sub_000000014014E1E0(tMovie.szPicture, "%s%s%s", "data/hd/global/video/", szVideo, ".webm");
        sub_000000014014E1E0(tMovie.szSound, "%s%s%s", "data/hd/local/video/", szVideo, ".flac");
        {
            auto nEvent = HashName("Play");
            auto nPlayer = HashName("MoviePlayerMessage");
            Event_140D3AD80 tPlay;
            tPlay.pData = nullptr;
            tPlay.nManager = nPlayer;
            tPlay.nEvent = nEvent;
            tPlay.bOwned = false;
            sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tPlay), &tMovie, sizeof(tMovie));
            Send(&tPlay);
        }
        auto nPlayer = HashName("MoviePlayerMessage");
        auto nEvent = HashName("DisableHoldToSkip");
        Event_140D3AD80 tSkip;
        tSkip.pData = nullptr;
        tSkip.bOwned = true;
        tSkip.nManager = nPlayer;
        tSkip.nEvent = nEvent;
        Send(&tSkip);
    }
    for (Widget* pChild : *pPanel)
        if (pChild->active)
            pChild->OnActivate();
}
