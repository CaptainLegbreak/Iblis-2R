union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Callback_14023B470
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Invoke(const unsigned char& nPack, const char* const& pName);
};

// A tagged small-buffer slot: the held callback is inline, or on the heap when bit 0 is set.
struct Function_14023B470
{
    Tagged14005F1C0 tTagged;      // 0x00

    Function_14023B470(const Function_14023B470& tOther);

    Callback_14023B470* Get()
    {
        return tTagged.bHeap ? (Callback_14023B470*)(tTagged.nValue & ~1ull) : (Callback_14023B470*)&tTagged;
    }

    ~Function_14023B470()
    {
        Callback_14023B470* pHeld = Get();
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};

struct Pack_14023B470
{
    unsigned char nId;          // 0x00
    const char* pName;          // 0x08
};

// Hands the language pack of the given language (1-12; the pack ids run in a different order) to the callback, then destroys the callback.
// 0x000000014023B470
void sub_000000014023B470(int nLanguage, Function_14023B470 tCallback)
{
    Pack_14023B470 tPack;
    switch (nLanguage)
    {
    case 1: tPack.pName = "German Language Pack"; tPack.nId = 6; break;
    case 2: tPack.pName = "Spanish Language Pack"; tPack.nId = 7; break;
    case 3: tPack.pName = "French Language Pack"; tPack.nId = 8; break;
    case 4: tPack.pName = "Italian Language Pack"; tPack.nId = 9; break;
    case 6: tPack.pName = "Polish Language Pack"; tPack.nId = 10; break;
    case 5: tPack.pName = "Korean Language Pack"; tPack.nId = 11; break;
    case 9: tPack.pName = "Chinese(Trad) Language Pack"; tPack.nId = 12; break;
    case 10: tPack.pName = "Spanish(MX) Language Pack"; tPack.nId = 13; break;
    case 11: tPack.pName = "Japanese Language Pack"; tPack.nId = 14; break;
    case 12: tPack.pName = "Portuguese(BR) Language Pack"; tPack.nId = 15; break;
    case 7: tPack.pName = "Russian Language Pack"; tPack.nId = 16; break;
    case 8: tPack.pName = "Chinese(Simpl) Language Pack"; tPack.nId = 17; break;
    default: return;
    }
    tCallback.Get()->Invoke(tPack.nId, tPack.pName);
}
