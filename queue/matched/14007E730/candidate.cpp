struct Element140C89D70{char unknown[0x60];int state;char tail[4];};
struct Owner_140085B40;
Element140C89D70* sub_0000000140085B40(Owner_140085B40* self);   // 0x0000000140085B40

struct Manager_C84210;
Manager_C84210* sub_0000000140C84210();   // 0x0000000140C84210

struct Sub_140078720;
struct Message_140078720;
Sub_140078720* sub_0000000140078720(Message_140078720* pThis);   // 0x0000000140078720

void sub_0000000140C95A90(unsigned long long nIndex);   // 0x0000000140C95A90

extern unsigned char g_0000000141D6826D; // 0x0000000141D6826D
extern int g_0000000141D6829C;   // 0x0000000141D6829C

// The input state: for each button whether it went down and whether it is held.
struct Buttons_14007E730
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

struct Input_14007E730
{
    Buttons_14007E730* pButtons;            // 0x00
};

void* sub_0000000140180070();   // 0x0000000140180070

// The sub-message fields this function sets.
struct SubView_14007E730
{
    char unk0x00[0x10];
    unsigned int nHasBits;                  // 0x10
    char unk0x14[0x20 - 0x14];
    bool bValue;                            // 0x20
};

static __forceinline Element140C89D70* NextSlot_14007E730()
{
    return sub_0000000140085B40(reinterpret_cast<Owner_140085B40*>(reinterpret_cast<char*>(sub_0000000140C84210()) + 0x9B0));
}

static __forceinline bool Pressed_14007E730(unsigned char nDown, unsigned char nHeld)
{
    return (nDown & 1) && !(nHeld & 1);
}

// Sends event 0xB with its flag set when a button was just pressed, and sends it plain when the other mode is on
// and input is not blocked.
// 0x000000014007E730
void sub_000000014007E730()
{
    Input_14007E730* pInput = static_cast<Input_14007E730*>(sub_0000000140180070());
    if (g_0000000141D6829C && pInput)
    {
        Buttons_14007E730* pButtons = pInput->pButtons;
        if (Pressed_14007E730(pButtons->nDown0, pButtons->nHeld0) || Pressed_14007E730(pButtons->nDown1, pButtons->nHeld1)
            || Pressed_14007E730(pButtons->nDown2, pButtons->nHeld2) || Pressed_14007E730(pButtons->nDown3, pButtons->nHeld3))
        {
            Element140C89D70* pSlot = NextSlot_14007E730();
            SubView_14007E730* pSub = reinterpret_cast<SubView_14007E730*>(sub_0000000140078720(reinterpret_cast<Message_140078720*>(pSlot)));
            pSub->nHasBits |= 2;
            pSub->bValue = true;
            pSlot->state = 2;
            sub_0000000140C95A90(0xB);
        }
    }
    if (g_0000000141D6826D && pInput && !(pInput->pButtons->nBlocked & 1))
    {
        NextSlot_14007E730()->state = 2;
        sub_0000000140C95A90(0xB);
    }
}
