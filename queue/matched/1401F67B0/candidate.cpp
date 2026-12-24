union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Callback_1401F67B0
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Invoke(const unsigned char& nPack, const char* const& pName);
};

// A tagged small-buffer slot: the held callback is inline, or on the heap when bit 0 is set.
struct Function_1401F67B0
{
    Tagged14005F1C0 tTagged;      // 0x00

    Function_1401F67B0(const Function_1401F67B0& tOther);

    Callback_1401F67B0* Get()
    {
        return tTagged.bHeap ? (Callback_1401F67B0*)(tTagged.nValue & ~1ull) : (Callback_1401F67B0*)&tTagged;
    }

    ~Function_1401F67B0()
    {
        Callback_1401F67B0* pHeld = Get();
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
};

struct Pack_1401F67B0
{
    unsigned char nId;          // 0x00
    const char* pName;          // 0x08
};

// Hands the language pack of the given language (1-12; the pack ids run in a different order) to the callback, then destroys the callback.
// 0x00000001401F67B0
void sub_00000001401F67B0(int nLanguage, Function_1401F67B0 tCallback)
{
    Pack_1401F67B0 tPack;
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
