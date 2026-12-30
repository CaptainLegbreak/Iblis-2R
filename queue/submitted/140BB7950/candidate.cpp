 
// The game client's network session: takes its state from the registry and tells the listener about a change.
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
int sub_0000000140B8A280();   // 0x0000000140B8A280

struct Listener_140BB7950
{
    virtual void V00();
    virtual void Notify(const int& nEvent);   // +0x08
};
// A listener that is kept in place, or, when the lowest bit is set, somewhere else.
struct ListenerSlot_140BB7950
{
    union
    {
        unsigned long long nBits;           // 0x00
        char aPlace[0x20];
    };

    bool IsElsewhere() const { return (nBits & 1) != 0; }
    Listener_140BB7950* Get()
    {
        if (IsElsewhere())
            return (Listener_140BB7950*)(nBits & ~1ull);
        return (Listener_140BB7950*)aPlace;
    }
    void Notify(int nEvent)
    {
        if (Get())
        {
            const int n = nEvent;
            Get()->Notify(n);
        }
    }
};
struct State_140BB7950
{
    char a00[0x508578];
    char a508578[0x160];                    // 0x508578
    void* p5086D8;                          // 0x5086D8
    char a5086E0[0x28];
    void* p508708;                          // 0x508708
    char a508710[0x1C];
    unsigned int n50872C;                   // 0x50872C
    bool bLost;                             // 0x508730
    char a508731[0x4B7DF];
    ListenerSlot_140BB7950 tListener;       // 0x553F10
};
int sub_0000000140BB3DA0(void* pSubsystem);   // 0x0000000140BB3DA0
inline State_140BB7950* GetState() { return (State_140BB7950*)sub_0000000140B8B7B0(); }

struct Session_140BB7950
{
    char a00[8];
    int nState;                             // 0x08
    char a0C[0x1C];
    int nReason;                            // 0x28
    char a2C[4];
    unsigned long long nDetail;             // 0x30
    unsigned long long n38;                 // 0x38

    void sub_0000000140BB7950();   // 0x0000000140BB7950
};

// 0x0000000140BB7950
void Session_140BB7950::sub_0000000140BB7950()
{
    if (nState == 2)
    {
        const int nPhase = sub_0000000140B8A280();
        const State_140BB7950* const pState = GetState();
        if (pState->p5086D8 && pState->p508708)
            nState = 1;
        else if (nPhase == 4)
        {
            const unsigned int nWhy = GetState()->n50872C;
            nReason = 2;
            nDetail = nWhy;
            n38 = 0;
            nState = nPhase;
            GetState()->tListener.Notify(2);
            nState = 4;
        }
        if (GetState()->bLost)
        {
            GetState()->tListener.Notify(4);
            GetState()->bLost = false;
        }
    }
    if (nState == 3)
    {
        switch (sub_0000000140BB3DA0(GetState()->a508578))
        {
        case 0:
        case 6:
            nState = 0;
            break;
        } 
    }
}
