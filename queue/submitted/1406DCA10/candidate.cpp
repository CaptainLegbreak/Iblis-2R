unsigned int sub_00000001402C2400(const char* szText, unsigned int nHash);   // 0x00000001402C2400

struct Hash_1406DCA10
{
    unsigned int nHash;

    Hash_1406DCA10(const char* szText);
};

// 0x00000001406DCA10
Hash_1406DCA10::Hash_1406DCA10(const char* szText)
{
    unsigned char c = (unsigned char)*szText;
    nHash = 0x811C9DC5;
    unsigned int nValue = 0x811C9DC5;
    if (c)
        nValue = sub_00000001402C2400(szText + 1, (nValue ^ c) * 0x1000193);
    nHash = nValue;
}
