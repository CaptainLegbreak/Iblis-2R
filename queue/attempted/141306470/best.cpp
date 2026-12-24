struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

void sub_000000014005EEE0(void* pOwner, void* pData, __int64 nCount);   // 0x000000014005EEE0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

// The progress callback: called with the sink's position and the write's token.
struct Callback_141306470
{
    virtual void Slot00();
    virtual void Invoke(long long&& nPosition, void*&& pToken);   // +0x08
};

struct Sink_141306470
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual bool Write(const void* pData, unsigned long long* pSize);   // +0x20
    virtual void Slot28();
    virtual long long Position();           // +0x30
    virtual void* Begin();                  // +0x38
    virtual void End(void* pToken);         // +0x40
};

struct Stream_141306470
{
    char unk0x000[0x28];
    Tagged14005F1C0 tCallback;              // 0x028
    char unk0x030[0xB1 - 0x30];
    bool bBuffered;                         // 0x0B1
    char unk0x0B2[0x190 - 0xB2];
    char tBuffer[0x28];                     // 0x190
    Sink_141306470* pSink;                  // 0x1B8
    char unk0x1C0[8];
    char tSection[0x28];                    // 0x1C8 (CRITICAL_SECTION)

    Callback_141306470* GetCallback()
    {
        return tCallback.bHeap ? (Callback_141306470*)(tCallback.nValue & ~1ull) : (Callback_141306470*)&tCallback;
    }
};

inline void* Copy_141306470(void* p) { return p; }

// Writes bytes under the stream's lock: into the buffer when buffered, else straight to the sink, telling the callback
// where the sink now is. False when there is no sink or the sink's write fails.
// 0x0000000141306470
bool sub_0000000141306470(Stream_141306470* pThis, const void* pData, unsigned long long nSize)
{
    bool bResult = false;
    EnterCriticalSection((CRITICAL_SECTION*)pThis->tSection);
    if (pThis->pSink)
    {
        if (pThis->bBuffered)
        {
            sub_000000014005EEE0(pThis->tBuffer, (void*)pData, nSize);
            bResult = true;
        }
        else if (nSize > 0)
        {
            if (pThis->pSink->Write(pData, &nSize))
            {
                void* pToken = pThis->pSink->Begin();
                if (pThis->GetCallback())
                    pThis->GetCallback()->Invoke(pThis->pSink->Position(), Copy_141306470(pToken));
                pThis->pSink->End(pToken);
                bResult = true;
            }
        }
        else
        {
            bResult = true;
        }
    }
    LeaveCriticalSection((CRITICAL_SECTION*)pThis->tSection);
    return bResult;
}
