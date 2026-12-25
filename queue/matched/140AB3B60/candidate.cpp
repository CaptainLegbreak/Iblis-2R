void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
struct FileMeta_140AB3B60
{
    int nFlags;                             // 0x00
    char pad004[0x08 - 0x04];
    char aInfo[0x1C - 0x08];                // 0x08
    char aKey[0x20];                        // 0x1C
};
struct Store_140AB3B60
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual unsigned char Query(void* pKey, unsigned long long nCount, FileMeta_140AB3B60* pMeta);
};
struct Index_140AB3B60;
struct Client_140AB3B60
{
    char pad000[0x2C0];
    char aIndex[0x9F8 - 0x2C0];             // 0x2C0
    Store_140AB3B60* pStore;                     // 0x9F8
};
unsigned char sub_0000000140AB8B20(Index_140AB3B60* pIndex, const char* szPath, void* pInfo);   // 0x0000000140AB8B20

// Looks the path up: its flags, and with flag 2 what the store knows as well. An unknown path has flags 0.
// 0x0000000140AB3B60
unsigned char sub_0000000140AB3B60(Client_140AB3B60* pClient, const char* szPath, FileMeta_140AB3B60* pMeta, int nFlags)
{
    if (!pClient)
    {
        sub_0000000140B57020("tact", 4, "<>", 0, "Unable to acquire file path meta data. Invalid tact instance.");
        return 3;
    }
    unsigned char nResult = sub_0000000140AB8B20(reinterpret_cast<Index_140AB3B60*>(pClient->aIndex), szPath, pMeta->aInfo);
    if (nResult != 0)
    {
        if (nResult == 6)
        {
            pMeta->nFlags = 0;
            return 0;
        }
        return nResult;
    }
    pMeta->nFlags = nFlags | 1;
    if (nFlags & 2)
        return pClient->pStore->Query(pMeta->aKey, 1, pMeta);
    return 0;
}
