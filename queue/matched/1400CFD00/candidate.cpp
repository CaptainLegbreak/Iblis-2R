struct Object_1400CFD00
{
    char unk0x00[0xC];
    int nActive;                            // 0x0C
};

extern bool g_0000000141DEBDE2;   // 0x0000000141DEBDE2
extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF
void sub_00000001400CC560(unsigned char nVersion, int nId, int nFlags);   // 0x00000001400CC560

// The first time an active object comes through, runs entries 0x219 to 0x21B once; always returns true.
// 0x00000001400CFD00
bool sub_00000001400CFD00(Object_1400CFD00* pObject)
{
    if (pObject && pObject->nActive && !g_0000000141DEBDE2)
    {
        g_0000000141DEBDE2 = true;
        sub_00000001400CC560(g_0000000141C78ABF, 0x219, 0);
        sub_00000001400CC560(g_0000000141C78ABF, 0x21A, 0);
        sub_00000001400CC560(g_0000000141C78ABF, 0x21B, 0);
    }
    return true;
}
