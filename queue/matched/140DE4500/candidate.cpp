// A child the panel owns; Destroy's flag says whether to free it as well.
struct Child_140DE4500
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Destroy(bool bFree);       // 0x40
};

template <class T>
inline void DestroyChild_140DE4500(T*& pChild, bool bFree)
{
    if (pChild)
    {
        pChild->Destroy(bFree);
        pChild = nullptr;
    }
}

struct LinkA_140DE4500
{
    char a000[0x218];
    void* pOwner;                           // 0x218
};

struct LinkB_140DE4500
{
    char a000[0x230];
    void* pOwner;                           // 0x230
};

struct Panel_140DE4500
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual int OnClose();                  // 0x68

    char a008[0x64];
    float fRange;                           // 0x6C
    float fScale;                           // 0x70
    char a074[0x14];
    Child_140DE4500* pContent;              // 0x88
    char a090[0x1E0];
    Child_140DE4500* pHeader;               // 0x270
    char a278[0x220];
    Child_140DE4500* pFooter;               // 0x498
    Child_140DE4500* p4A0;                  // 0x4A0
    Child_140DE4500* p4A8;                  // 0x4A8
    char a4B0[8];
    void* p4B8;                             // 0x4B8

    int Close();
};

// Closes the panel: unlinks the header and footer, asks the panel (stopping on a non-zero answer), destroys the
// children and resets the defaults.
// 0x0000000140DE4500
int Panel_140DE4500::Close()
{
    if (pHeader)
        reinterpret_cast<LinkA_140DE4500*>(pHeader)->pOwner = nullptr;
    if (pFooter)
        reinterpret_cast<LinkB_140DE4500*>(pFooter)->pOwner = nullptr;
    const int nResult = OnClose();
    if (nResult)
        return nResult;
    DestroyChild_140DE4500(pHeader, false);
    DestroyChild_140DE4500(pContent, false);
    DestroyChild_140DE4500(pFooter, true);
    DestroyChild_140DE4500(p4A0, true);
    DestroyChild_140DE4500(p4A8, true);
    fRange = 1000000.0f;
    fScale = 100.0f;
    p4B8 = nullptr;
    return 0;
}
