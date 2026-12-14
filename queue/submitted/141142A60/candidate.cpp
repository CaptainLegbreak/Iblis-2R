int sub_0000000141582BF4(void* pFile, long nOffset, int nOrigin);   // 0x0000000141582BF4
long sub_00000001415829DC(void* pFile);   // 0x00000001415829DC

struct Pos_141142A60
{
    long long nPos;
};

// A file-backed stream buffer: flushes, seeks the FILE by (offset, way) and reports the new position, or -1.
struct FileBuf_141142A60
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual int Sync();

    char pad8[0x38 - 0x8];
    void* pFile;                            // 0x38

    Pos_141142A60 SeekOff(long long nOffset, int nWay);
};

// 0x0000000141142A60
Pos_141142A60 FileBuf_141142A60::SeekOff(long long nOffset, int nWay)
{
    Pos_141142A60 tPos;
    if (pFile && Sync() != -1)
    {
        int nOrigin;
        switch (nWay)
        {
        case 0: nOrigin = 0; break;
        case 1: nOrigin = 1; break;
        case 2: nOrigin = 2; break;
        default:
            tPos.nPos = -1;
            return tPos;
        }
        if (sub_0000000141582BF4(pFile, (long)nOffset, nOrigin) == 0)
        {
            tPos.nPos = sub_00000001415829DC(pFile);
            return tPos;
        }
    }
    tPos.nPos = -1;
    return tPos;
}
