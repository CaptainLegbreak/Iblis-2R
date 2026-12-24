// One BER TLV (tag, length, value) element.
struct Tlv_140B37470
{
    const unsigned char* pStart;            // 0x00
    const unsigned char* pValue;            // 0x08
    const unsigned char* pEnd;              // 0x10
    unsigned char nClass;                   // 0x18
    unsigned char nTag;                     // 0x19
    unsigned char bConstructed;             // 0x1A
};

const unsigned char* sub_0000000140B37470(Tlv_140B37470* pTlv, const unsigned char* p, const unsigned char* pEnd);

// Parses one BER element from [p, pEnd) into pTlv: low tag numbers only, short or long definite lengths (up to 32
// bits), or an indefinite length for constructed elements (children parsed recursively up to the end-of-contents
// marker). Returns the end of the element, or null on malformed input or more than 256 KiB.
// 0x0000000140B37470
const unsigned char* sub_0000000140B37470(Tlv_140B37470* pTlv, const unsigned char* p, const unsigned char* pEnd)
{
    if (!p || !pEnd || p >= pEnd || *p == 0 || (unsigned long long)(pEnd - p) > 0x40000)
        return 0;
    pTlv->pStart = p;
    unsigned char nIdentifier = *p++;
    pTlv->bConstructed = (nIdentifier >> 5) & 1;
    pTlv->nClass = nIdentifier >> 6;
    unsigned char nTag = nIdentifier & 0x1F;
    if (nTag == 0x1F)
        return 0;
    pTlv->nTag = nTag;
    if (p >= pEnd)
        return 0;
    unsigned char nLengthByte = *p++;
    unsigned int nLength;
    if (!(nLengthByte & 0x80))
    {
        nLength = nLengthByte;
    }
    else
    {
        unsigned char nBytes = nLengthByte & 0x7F;
        if (nBytes == 0)
        {
            if (!pTlv->bConstructed)
                return 0;
            pTlv->pValue = p;
            if (p >= pEnd)
                return 0;
            do
            {
                if (*p == 0)
                {
                    pTlv->pEnd = p;
                    return p + 1;
                }
                Tlv_140B37470 tChild;
                p = sub_0000000140B37470(&tChild, p, pEnd);
                if (!p)
                    return 0;
            } while (p < pEnd);
            return 0;
        }
        if (nBytes > (unsigned long long)(pEnd - p))
            return 0;
        nLength = 0;
        do
        {
            if (nLength & 0xFF000000)
                return 0;
            nLength = (nLength << 8) | *p++;
        } while (--nBytes);
    }
    if (nLength > (unsigned long long)(pEnd - p))
        return 0;
    pTlv->pValue = p;
    pTlv->pEnd = p + nLength;
    return p + nLength;
}
