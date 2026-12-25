struct Element140C0E440{char unknown[0x60];int state;char tail[4];};
struct Owner_140076E30;
Element140C0E440* sub_0000000140076E30(Owner_140076E30* self);   // 0x0000000140076E30

struct Manager_C84210;
Manager_C84210* sub_0000000140C088E0();   // 0x0000000140C088E0

namespace Blizzard { namespace Telemetry { namespace Fenway { namespace Client {
class ActUpdated_ActSessionDetails;
class ActUpdated
{
public:
    ActUpdated_ActSessionDetails* mutable_act_session_details();   // 0x000000014006E7E0
};
} } } }

void sub_0000000140C1A160(unsigned long long nIndex);   // 0x0000000140C1A160

extern unsigned char g_0000000141C79061; // 0x0000000141C79061
extern int g_0000000141C79078;   // 0x0000000141C79078

// The input state: for each button whether it went down and whether it is held.
struct Buttons_1400729B0
{
    char unk0x00[0x0C];
    unsigned char nDown0;                   // 0x0C
    char unk0x0D;
    unsigned char nHeld0;                   // 0x0E
    char unk0x0F[0x1C - 0x0F];
    unsigned char nDown1;                   // 0x1C
    char unk0x1D;
    unsigned char nHeld1;                   // 0x1E
    char unk0x1F[0x2C - 0x1F];
    unsigned char nDown2;                   // 0x2C
    char unk0x2D;
    unsigned char nHeld2;                   // 0x2E
    char unk0x2F[0x36 - 0x2F];
    unsigned char nDown3;                   // 0x36
    char unk0x37;
    unsigned char nHeld3;                   // 0x38
    char unk0x39[0x50 - 0x39];
    unsigned char nBlocked;                 // 0x50
};

struct Input_1400729B0
{
    Buttons_1400729B0* pButtons;            // 0x00
};

extern Input_1400729B0* g_0000000141DEBD08;   // 0x0000000141DEBD08
// iblis: differs the same object, under the type this unit uses

// The sub-message fields this function sets.
struct SubView_1400729B0
{
    char unk0x00[0x10];
    unsigned int nHasBits;                  // 0x10
    char unk0x14[0x20 - 0x14];
    bool bValue;                            // 0x20
};

static __forceinline Element140C0E440* NextSlot_1400729B0()
{
    return sub_0000000140076E30(reinterpret_cast<Owner_140076E30*>(reinterpret_cast<char*>(sub_0000000140C088E0()) + 0x9B0));
}

static __forceinline bool Pressed_1400729B0(unsigned char nDown, unsigned char nHeld)
{
    return (nDown & 1) && !(nHeld & 1);
}

// Sends event 0xB with its flag set when a button was just pressed, and sends it plain when the other mode is on
// and input is not blocked.
// 0x00000001400729B0
void sub_00000001400729B0()
{
    Input_1400729B0* pInput = g_0000000141DEBD08;
    if (g_0000000141C79078 && pInput)
    {
        Buttons_1400729B0* pButtons = pInput->pButtons;
        if (Pressed_1400729B0(pButtons->nDown0, pButtons->nHeld0) || Pressed_1400729B0(pButtons->nDown1, pButtons->nHeld1)
            || Pressed_1400729B0(pButtons->nDown2, pButtons->nHeld2) || Pressed_1400729B0(pButtons->nDown3, pButtons->nHeld3))
        {
            Element140C0E440* pSlot = NextSlot_1400729B0();
            SubView_1400729B0* pSub = reinterpret_cast<SubView_1400729B0*>(reinterpret_cast<Blizzard::Telemetry::Fenway::Client::ActUpdated*>(pSlot)->mutable_act_session_details());
            pSub->nHasBits |= 2;
            pSub->bValue = true;
            pSlot->state = 2;
            sub_0000000140C1A160(0xB);
        }
    }
    if (g_0000000141C79061 && pInput && !(pInput->pButtons->nBlocked & 1))
    {
        NextSlot_1400729B0()->state = 2;
        sub_0000000140C1A160(0xB);
    }
}
