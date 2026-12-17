// libwebm's mkvparser::IMkvReader.
class IMkvReader_1407D9820
{
public:
    virtual int Read(long long nPosition, long nLength, unsigned char* pBuffer) = 0;
    virtual int Length(long long* pTotal, long long* pAvailable) = 0;
};

// libwebm's mkvparser::GetUIntLength: the length of the EBML number at nPosition.
// 0x1407D9820
long long sub_00000001407D9820(IMkvReader_1407D9820* pReader, long long nPosition, long& nLength)
{
    if (!pReader || nPosition < 0)
        return -2;

    long long nTotal, nAvailable;

    int nStatus = pReader->Length(&nTotal, &nAvailable);
    if (nStatus < 0 || (nTotal >= 0 && nAvailable > nTotal))
        return -2;

    nLength = 1;

    if (nPosition >= nAvailable)
        return nPosition;

    unsigned char b;

    nStatus = pReader->Read(nPosition, 1, &b);

    if (nStatus != 0)
        return nStatus;

    if (b == 0)
        return -2;

    unsigned char m = 0x80;

    while (!(b & m))
    {
        m >>= 1;
        ++nLength;
    }

    return 0;
}
