#include <atomic>
struct IAllocator_415AEB00
{
    struct Table
    {
        void* p00;                          // 0x00
        void* (*pfnAllocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlignment);   // 0x08
    };
    Table* pTable;                          // 0x00
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Place_140060130
{
    unsigned long long a[3];
};
struct Record_140060130
{
    int nFrame;                             // 0x00
    unsigned int nMessage;                  // 0x04
    union
    {
        struct
        {
            unsigned long long wParam;      // 0x08
            long long lParam;               // 0x10
            void* p18;                      // 0x18
        };
        Place_140060130 tPlace;             // 0x08
    };
};
struct Holder_140060130
{
    Record_140060130 aRecords[500];         // 0x0000
    int nWritten;                           // 0x3E80
    int nRead;                              // 0x3E84
    Holder_140060130* pNext;                // 0x3E88
};
struct Settings_077F30
{
    char pad00[0x14];
    int nFrame;                             // 0x14
};
extern Holder_140060130* g_00000001418E5C90;   // 0x00000001418E5C90
extern unsigned char g_0000000141C79061;   // 0x0000000141C79061
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
extern std::atomic<bool> g_0000000141D39C9A;   // 0x0000000141D39C9A
extern int g_0000000141DDF13C;   // 0x0000000141DDF13C
extern int g_0000000141DDF124;   // 0x0000000141DDF124
bool sub_000000014006E900(bool bQuick);   // 0x000000014006E900
void sub_000000014007ACB0(unsigned int nMsg, unsigned long long wParam, long long lParam, void* p4, void* pUnused);   // 0x000000014007ACB0

inline Holder_140060130* AddHolder()
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = pAllocator->pTable->pfnAllocate;
    Holder_140060130* pNew = static_cast<Holder_140060130*>(pfnAllocate(pAllocator, sizeof(Holder_140060130), 16));
    Holder_140060130* pOld = g_00000001418E5C90;
    g_00000001418E5C90 = pNew;
    pNew->nWritten = 0;
    pNew->nRead = 0;
    pOld->pNext = pNew;
    pNew->pNext = nullptr;
    return pNew;
}
inline bool IsSet(const unsigned char& b) { return b != 0; }
inline void Record(unsigned int nMsg, unsigned long long wParam, long long lParam, void* p4)
{
    Holder_140060130* pHolder = g_00000001418E5C90;
    if (pHolder->nWritten >= 500)
        pHolder = AddHolder();
    Record_140060130* pRecord = &pHolder->aRecords[pHolder->nWritten];
    const unsigned char& bPaused = g_0000000141C79061;
    ++pHolder->nWritten;
    if (bPaused != 0)
        return;
    pRecord->nFrame = g_0000000141D22448->nFrame;
    pRecord->nMessage = nMsg;
    switch (nMsg)
    {
    case 1:
    case 6:
    case 10:
    case 11:
    case 12:
    case 14:
        pRecord->wParam = wParam;
        pRecord->lParam = lParam;
        pRecord->p18 = p4;
        break;
    case 2:
    case 8:
    case 9:
        pRecord->tPlace = *reinterpret_cast<const Place_140060130*>(wParam);
        break;
    }
}

inline bool IsBusy() { return reinterpret_cast<std::atomic<bool>&>(g_0000000141D39C9A).load(); }
inline bool IsBusy2() { return g_0000000141D39C9A.load(std::memory_order_relaxed); }
inline void RecordMessage(unsigned int nMsg, unsigned long long wParam, long long lParam, void* p4, void* p5)
{
    if (g_0000000141DDF13C == 0)
        return;
    switch (nMsg)
    {
    case 1:
    case 2:
    case 6:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 14:
        Record(nMsg, wParam, lParam, p4);
        break;
    }
}
inline int IsReplaying() { return g_0000000141DDF124; }

// Handles a message of the game's window: keeps it in the recording that is under way, and passes it on.
// 0x0000000140060130
void sub_0000000140060130(unsigned int nMsg, unsigned long long wParam, long long lParam, void* p4, void* p5)
{
    if (!IsBusy() && sub_000000014006E900(true))
        RecordMessage(nMsg, wParam, lParam, p4, p5);
    if (!IsReplaying() || nMsg == 6)
        sub_000000014007ACB0(nMsg, wParam, lParam, p4, p4);
}
