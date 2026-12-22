// Sets an entity's visibility flag in the scene's table; when the stored flag changes, tells the renderer.
struct Handle_140980790
{
    void* pId;                                      // 0x00
};
struct Entry_140980790
{
    void* pKey;                                     // 0x00
    bool bInitial;                                  // 0x08
    bool bCurrent;                                  // 0x09
};
struct InsertResult_140980790
{
    Entry_140980790* pEntry;                        // 0x00
    bool bInserted;                                 // 0x08
};
struct Map_140980790;
void sub_0000000140999120(Map_140980790* pMap, InsertResult_140980790* pResult, bool bValue, Handle_140980790** ppKey);   // 0x0000000140999120
struct Renderer_140980790
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41();
    virtual void SetVisible(void* pId, bool bOld, bool bNew, int nLayer);   // 0x150
};
struct Device_140980790
{
    char unk0x00[0x20];
    Renderer_140980790 tRenderer;                   // 0x20
};
struct Host_140980790
{
    char unk0x00[0x08];
    Device_140980790* pDevice;                      // 0x08
};
struct Scene_140980790
{
    Host_140980790* pPrimary;                       // 0x00
    Host_140980790* pFallback;                      // 0x08
    char unk0x10[0x20];
    char tMap[1];                                   // 0x30
    Host_140980790* GetHost() { return pPrimary ? pPrimary : pFallback; }
};
// 0x0000000140980790
void sub_0000000140980790(Handle_140980790* pHandle, Scene_140980790* pScene, bool bVisible)
{
    if (!pHandle || !pHandle->pId)
        return;
    Handle_140980790* pKey = pHandle;
    InsertResult_140980790 tResult;
    sub_0000000140999120(reinterpret_cast<Map_140980790*>(pScene->tMap), &tResult, bVisible, &pKey);
    if (tResult.bInserted)
    {
        Entry_140980790* pNew = tResult.pEntry;
        pNew->bInitial = bVisible;
        pNew->bCurrent = bVisible;
        return;
    }
    Entry_140980790* pEntry = tResult.pEntry;
    bool bOld = pEntry->bCurrent;
    if (bOld == bVisible)
        return;
    if (Host_140980790* pHost = pScene->GetHost())
        pHost->pDevice->tRenderer.SetVisible(pHandle->pId, bOld, bVisible, -1);
    pEntry->bCurrent = bVisible;
}
