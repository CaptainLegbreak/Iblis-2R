int sub_00000001414F44D4(void* pFile, long nOffset, int nOrigin);   // 0x00000001414F44D4
long sub_00000001414F42BC(void* pFile);   // 0x00000001414F42BC

struct Pos_1410BE420
{
    long long nPos;
};

// A file-backed stream buffer: flushes, seeks the FILE by (offset, way) and reports the new position, or -1.
struct FileBuf_1410BE420
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual int Sync();

    char pad8[0x38 - 0x8];
    void* pFile;                            // 0x38

    Pos_1410BE420 SeekOff(long long nOffset, int nWay);
};

// 0x00000001410BE420
Pos_1410BE420 FileBuf_1410BE420::SeekOff(long long nOffset, int nWay)
{
    Pos_1410BE420 tPos;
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
        if (sub_00000001414F44D4(pFile, (long)nOffset, nOrigin) == 0)
        {
            tPos.nPos = sub_00000001414F42BC(pFile);
            return tPos;
        }
    }
    tPos.nPos = -1;
    return tPos;
}
