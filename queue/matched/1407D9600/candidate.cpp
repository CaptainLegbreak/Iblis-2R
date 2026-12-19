// iblis: std:c++17
// libwebm (BSD-style licence, (c) The WebM project authors): mkvparser::ReadUInt, which reads an EBML variable-length
// unsigned integer; the number of leading zero bits of its first byte gives its length.

namespace mkvparser
{
const long long E_FILE_FORMAT_INVALID = -2;
const long long E_BUFFER_NOT_FULL = -3;

class IMkvReader
{
public:
    virtual int Read(long long pos, long len, unsigned char* buf) = 0;
    virtual int Length(long long* total, long long* available) = 0;

protected:
    virtual ~IMkvReader() {}
};

// 0x00000001407D9600
long long ReadUInt(IMkvReader* pReader, long long pos, long& len)
{
    if (!pReader || pos < 0)
        return E_FILE_FORMAT_INVALID;

    unsigned char b;
    // non-original form: libwebm writes `len = 1;` before the call; the retail code loads the vtable first and stores
    // len after it (LTCG scheduling), which a per-unit compile only reproduces with the store inside the argument
    int status = pReader->Read(pos, len = 1, &b);

    if (status < 0)  // error or underflow
        return status;

    if (status > 0)  // interpreted as "underflow"
        return E_BUFFER_NOT_FULL;

    if (b == 0)  // we can't handle u-int values larger than 8 bytes
        return E_FILE_FORMAT_INVALID;

    unsigned char m = 0x80;

    while (!(b & m))
    {
        m >>= 1;
        ++len;
    }

    long long result = b & (~m);
    ++pos;

    for (int i = 1; i < len; ++i)
    {
        status = pReader->Read(pos, 1, &b);

        if (status < 0)
        {
            len = 1;
            return status;
        }

        if (status > 0)
        {
            len = 1;
            return E_BUFFER_NOT_FULL;
        }

        result <<= 8;
        result |= b;

        ++pos;
    }

    return result;
}
}
