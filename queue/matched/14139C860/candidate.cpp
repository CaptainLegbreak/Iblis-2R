// Peeks at the next byte of a stream buffer: straight from the get area when it has one, otherwise by taking one
// with uflow (slot 7) and putting it back with pbackfail (slot 4). -1 at the end.

struct StreamBuf_000000014139C860
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual int pbackfail(int nMeta);       // slot 4 (0x20)
    virtual void Slot05();
    virtual void Slot06();
    virtual int uflow();                    // slot 7 (0x38)

    char* _Gfirst;                          // 0x08
    char* _Pfirst;                          // 0x10
    char** _IGfirst;                        // 0x18
    char** _IPfirst;                        // 0x20
    char* _Gnext;                           // 0x28
    char* _Pnext;                           // 0x30
    char** _IGnext;                         // 0x38
    char** _IPnext;                         // 0x40
    int _Gcount;                            // 0x48
    int _Pcount;                            // 0x4C
    int* _IGcount;                          // 0x50

    char* gptr() const { return *_IGnext; }
    char* egptr() const { return *_IGnext + *_IGcount; }
};

// 0x000000014139C860
int sub_000000014139C860(StreamBuf_000000014139C860* pThis)
{
    char* pNext = pThis->gptr();
    if (pNext && pNext < pThis->egptr())
        return static_cast<unsigned char>(*pNext);
    int nMeta = pThis->uflow();
    if (nMeta == -1)
        return nMeta;
    pThis->pbackfail(nMeta);
    return nMeta;
}
