// Refreshes the text at 0x200: when the flag at 0x1F6 is set and there is a source at 0x90, it is rebuilt from the
// value at 0x88 (0x140676940) and moved in; otherwise it is emptied and the flag at 0x1F7 is cleared.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    ~String_140088E90()
    {
        if (!bLocal)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90

    String_140088E90& operator=(String_140088E90&& tOther)
    {
        MoveFrom(tOther);
        return *this;
    }
};

struct Panel_1406770C0
{
    char aUnknown000[0x88];
    void* p88;                    // 0x088
    void* p90;                    // 0x090
    char aUnknown098[0x1F6 - 0x98];
    bool b1F6;                    // 0x1F6
    bool b1F7;                    // 0x1F7
    char aUnknown1F8[0x200 - 0x1F8];
    String_140088E90 tText;       // 0x200

    String_140088E90 sub_0000000140676940(void* pSource);   // 0x0000000140676940
    void sub_00000001406770C0();
};

// 0x00000001406770C0
void Panel_1406770C0::sub_00000001406770C0()
{
    if (b1F6 && p90)
    {
        tText = sub_0000000140676940(p88);
    }
    else
    {
        sub_0000000140069E00(&tText, g_00000001415F6C40, 0);
        b1F7 = false;
    }
}
