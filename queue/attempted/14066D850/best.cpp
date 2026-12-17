struct UI
{
    char aUnk00[0xD0];
    void* group;                          // 0xD0
};

extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct Group_14066D850
{
    char aUnk000[0x178];
    void* pFocus;                         // 0x178
};

struct Widget_14066D850
{
    virtual void vfunc00(); virtual void vfunc01(); virtual void vfunc02(); virtual void vfunc03();
    virtual void vfunc04(); virtual void vfunc05(); virtual void vfunc06(); virtual void vfunc07();
    virtual void vfunc08(); virtual void vfunc09(); virtual void vfunc10(); virtual void vfunc11();
    virtual void vfunc12(); virtual void vfunc13(); virtual void vfunc14(); virtual void vfunc15();
    virtual void vfunc16(); virtual void vfunc17(); virtual void vfunc18(); virtual void vfunc19();
    virtual void vfunc20(); virtual void vfunc21(); virtual void vfunc22();
    virtual void Relayout();                  // +0xB8
    char aUnk008[0x578 - 0x008];
    bool bFocused;                            // 0x578
    bool bDirty;                              // 0x579
    char aUnk57A[0x610 - 0x57A];
    int nState;                               // 0x610
    char aUnk614[0x6E8 - 0x614];
    int nCurrentState;                        // 0x6E8
    int nBaseState;                           // 0x6EC
    char aUnk6F0[0x788 - 0x6F0];
    int nX;                                   // 0x788
    int nY;                                   // 0x78C
    char aUnk790[0x948 - 0x790];
    int nOffsetX;                             // 0x948
    int nOffsetY;                             // 0x94C
    int nLocalX;                              // 0x950
    int nLocalY;                              // 0x954
    char aUnk958[0x9C0 - 0x958];
    int nParentX;                             // 0x9C0
    int nParentY;                             // 0x9C4

    int GetLocalX()
    {
        return nCurrentState == nBaseState ? nLocalX + nOffsetX : nLocalX;
    }
    int GetLocalY()
    {
        return nCurrentState == nBaseState ? nLocalY + nOffsetY : nLocalY;
    }
};

// 0x000000014066D850
bool sub_000000014066D850(Widget_14066D850* pWidget, bool bRelayout)
{
    bool bDirty = pWidget->bDirty;
    if (bDirty)
    {
        pWidget->bDirty = false;
        pWidget->bFocused = ((Group_14066D850*)g_0000000141EF6910->group)->pFocus == pWidget;
        if (bRelayout)
        {
            pWidget->nState = pWidget->nCurrentState;
            pWidget->nX = pWidget->GetLocalX() + pWidget->nParentX;
            pWidget->nY = pWidget->GetLocalY() + pWidget->nParentY;
            pWidget->Relayout();
        }
    }
    return bDirty;
}
