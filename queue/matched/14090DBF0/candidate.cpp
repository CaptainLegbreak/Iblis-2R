// Sets an entity's visibility flag in the scene's table; when the stored flag changes, tells the renderer.
struct Handle_14090DBF0
{
    void* pId;                                      // 0x00
};
struct Entry_14090DBF0
{
    void* pKey;                                     // 0x00
    bool bInitial;                                  // 0x08
    bool bCurrent;                                  // 0x09
};
struct InsertResult_14090DBF0
{
    Entry_14090DBF0* pEntry;                        // 0x00
    bool bInserted;                                 // 0x08
};
struct Map_14090DBF0;
void sub_0000000140926550(Map_14090DBF0* pMap, InsertResult_14090DBF0* pResult, bool bValue, Handle_14090DBF0** ppKey);   // 0x0000000140926550
struct Renderer_14090DBF0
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
struct Device_14090DBF0
{
    char unk0x00[0x20];
    Renderer_14090DBF0 tRenderer;                   // 0x20
};
struct Host_14090DBF0
{
    char unk0x00[0x08];
    Device_14090DBF0* pDevice;                      // 0x08
};
struct Scene_14090DBF0
{
    Host_14090DBF0* pPrimary;                       // 0x00
    Host_14090DBF0* pFallback;                      // 0x08
    char unk0x10[0x20];
    char tMap[1];                                   // 0x30
    Host_14090DBF0* GetHost() { return pPrimary ? pPrimary : pFallback; }
};
// 0x000000014090DBF0
void sub_000000014090DBF0(Handle_14090DBF0* pHandle, Scene_14090DBF0* pScene, bool bVisible)
{
    if (!pHandle || !pHandle->pId)
        return;
    Handle_14090DBF0* pKey = pHandle;
    InsertResult_14090DBF0 tResult;
    sub_0000000140926550(reinterpret_cast<Map_14090DBF0*>(pScene->tMap), &tResult, bVisible, &pKey);
    if (tResult.bInserted)
    {
        Entry_14090DBF0* pNew = tResult.pEntry;
        pNew->bInitial = bVisible;
        pNew->bCurrent = bVisible;
        return;
    }
    Entry_14090DBF0* pEntry = tResult.pEntry;
    bool bOld = pEntry->bCurrent;
    if (bOld == bVisible)
        return;
    if (Host_14090DBF0* pHost = pScene->GetHost())
        pHost->pDevice->tRenderer.SetVisible(pHandle->pId, bOld, bVisible, -1);
    pEntry->bCurrent = bVisible;
}
