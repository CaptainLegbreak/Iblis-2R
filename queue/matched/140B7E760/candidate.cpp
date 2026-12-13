struct Encoder_140B7E760
{
    char pad00[0x78];
    long long nLength;                      // 0x78
};

// Length of the data once base64 encoded, with a line break pair after every 76 characters.
// 0x0000000140B7E760
long long sub_0000000140B7E760(Encoder_140B7E760* pEncoder)
{
    long long nLength = pEncoder->nLength;
    if (nLength <= 0)
    {
        return nLength;
    }

    long long nEncoded = (nLength - 1) / 3 * 4 + 4;
    return nEncoded + (nEncoded - 1) / 76 * 2;
}
