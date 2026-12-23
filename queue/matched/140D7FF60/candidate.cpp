struct Link_140D7FF60
{
    Link_140D7FF60* pPrevious;
    Link_140D7FF60* pNext;
};
struct Voice_140D7FF60
{
    char unk000[0x90];
    void* pSound;                           // 0x090
    char unk098[0x78];
    unsigned int nId;                       // 0x110
    char unk114[0x8C];
    int aValues[8];                         // 0x1A0
    char unk1C0[0xE0];

    inline int GetValues(int* pFirst, int* pSecond, int* pThird, int* pFourth, int* pFifth, int* pSixth, int* pSeventh, int* pEighth) const
    {
        if (!pSound)
            return 36;
        if (pFirst)
            *pFirst = aValues[0];
        if (pSecond)
            *pSecond = aValues[1];
        if (pThird)
            *pThird = aValues[2];
        if (pFourth)
            *pFourth = aValues[3];
        if (pFifth)
            *pFifth = aValues[4];
        if (pSixth)
            *pSixth = aValues[5];
        if (pSeventh)
            *pSeventh = aValues[6];
        if (pEighth)
            *pEighth = aValues[7];
        return 0;
    }
};
struct Player_140D7FF60
{
    void* pVtbl;                            // 0x0000
    Player_140D7FF60* pNextLink;            // 0x0008
    char unk0010[0x238];
    int nVoices;                            // 0x0248
    Voice_140D7FF60* pVoices;               // 0x0250
    char unk0258[0x95A4 - 0x258];
    unsigned int nIndex;                    // 0x95A4

    Player_140D7FF60* Next() const { return pNextLink ? reinterpret_cast<Player_140D7FF60*>(reinterpret_cast<char*>(pNextLink) - 8) : nullptr; }
};
struct Holder_0000000140D5E9C0
{
    Player_140D7FF60* pFirst;               // 0x00
};
extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658

// A voice's id: its generation, its place, and which player it belongs to.
inline int FindVoice(unsigned int nHandle, Voice_140D7FF60** ppVoice)
{
    unsigned int nId = nHandle;
    const unsigned int nGeneration = (unsigned short)nId;
    const int nVoice = (nId >> 16) & 0xFFF;
    const unsigned int nPlayer = nId >> 28;
    if (!nGeneration)
        return 36;
    Player_140D7FF60* pEnd = g_0000000141998658->pFirst;
    for (Player_140D7FF60* p = pEnd->Next(); p != pEnd; p = p->Next())
    {
        if (p->nIndex == nPlayer)
        {
            if (!p->pVoices)
                return 79;
            if (nVoice >= p->nVoices)
                return 36;
            Voice_140D7FF60* pVoice = &p->pVoices[nVoice];
            if (nGeneration != 0xFFFF && pVoice->nId != nId)
            {
                if ((pVoice->nId & 0xFFFF) - nGeneration >= 2)
                    return 11;
                return 36;
            }
            *ppVoice = pVoice;
            return 0;
        }
    }
    return 36;
}

// Gives the eight values of a voice, each where it is asked for; all 0 when there is no such voice.
// 0x0000000140D7FF60
int sub_0000000140D7FF60(unsigned long long nId, int* pFirst, int* pSecond, int* pThird, int* pFourth, int* pFifth, int* pSixth, int* pSeventh, int* pEighth)
{
    Voice_140D7FF60* pVoice;
    const int nResult = FindVoice((unsigned int)nId, &pVoice);
    if (nResult)
    {
        if (pFirst)
            *pFirst = 0;
        if (pSecond)
            *pSecond = 0;
        if (pThird)
            *pThird = 0;
        if (pFourth)
            *pFourth = 0;
        if (pFifth)
            *pFifth = 0;
        if (pSixth)
            *pSixth = 0;
        if (pSeventh)
            *pSeventh = 0;
        if (pEighth)
            *pEighth = 0;
        return nResult;
    }
    return pVoice->GetValues(pFirst, pSecond, pThird, pFourth, pFifth, pSixth, pSeventh, pEighth);
}
