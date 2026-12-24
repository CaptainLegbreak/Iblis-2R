extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// Settings the owner reads its flags from.
struct Settings_1412B97D0
{
    char aUnknown00[0xA8];
    unsigned nFlags;                    // 0xA8
    char aUnknownAC[0xCD];
    bool bEnabled;                      // 0x179
};

class Source_1412B97D0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual bool IsReady();
};

class Sink_1412B97D0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Submit(void** ppData);
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Prepare();
};

struct Owner_1412B97D0
{
    char aUnknown00[0x58];
    Source_1412B97D0* pSource;          // 0x58
    char aUnknown60[0x88];
    Settings_1412B97D0* pSettings;      // 0xE8
    char aUnknownF0[0xF8];
    Sink_1412B97D0* pSink;              // 0x1E8
};

struct Object_1412B97D0
{
    void* pVtbl;                        // 0x00
    Owner_1412B97D0* pOwner;            // 0x08
};

extern void* volatile g_0000000141DCE268;   // 0x0000000141DCE268

// Notes the calling thread when tracing is on, then, when the owner is enabled and has a sink, prepares the sink if the source
// is ready and submits an empty entry to it. Always returns true.
// 0x00000001412B97D0
bool sub_00000001412B97D0(Object_1412B97D0* pThis)
{
    Owner_1412B97D0* pOwner = pThis->pOwner;
    Settings_1412B97D0* pSettings = pOwner->pSettings;
    if (pSettings && (unsigned char)(pSettings->nFlags >> 4) & 1 && g_0000000141DCE268)
        GetCurrentThreadId();
    if (pOwner->pSettings->bEnabled && pOwner->pSink)
    {
        if (pOwner->pSource->IsReady())
            pOwner->pSink->Prepare();
        void* pData = 0;
        pOwner->pSink->Submit(&pData);
    }
    return true;
}
