class Stream_1407A5490
{
public:
    virtual void Slot0();
    virtual unsigned long long Read(void* pBuffer, unsigned long long nSize);
    virtual void Seek(long long nOffset, int nOrigin);
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual unsigned long long GetRemaining();
};

// Reads a 4-byte header and returns its type byte when the header is 11 0B 00 followed by one of the known types
// (0x45, 0x69, 0xA9 or 0xC8 to 0xCA), else 0. With bRewind the stream goes back over what was read.
// 0x00000001407A5490
int sub_00000001407A5490(Stream_1407A5490* pStream, bool bRewind)
{
    if (pStream->GetRemaining() >= 4)
    {
        unsigned char aHeader[4];
        unsigned long long nRead = pStream->Read(aHeader, 4);
        int nType = nRead == 4 ? aHeader[3] : 0;
        if (aHeader[0] != 0x11 || aHeader[1] != 0x0B || aHeader[2] != 0 ||
            (aHeader[3] != 0x69 && aHeader[3] != 0x45 && aHeader[3] != 0xA9 && (unsigned char)(aHeader[3] - 0xC8) > 2))
            nType = 0;
        if (bRewind)
            pStream->Seek(-(long long)nRead, 1);
        return nType;
    }
    return 0;
}
