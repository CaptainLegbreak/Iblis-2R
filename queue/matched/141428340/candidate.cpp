// Botan's EMSA1::encoding_of (emsa1.cpp): the message must be exactly one hash output long, then it is encoded.
extern "C" __declspec(noreturn) void __stdcall _CxxThrowException(void* pObject, _ThrowInfo* pInfo);

struct SecureVector_141428340
{
    unsigned char* pBegin;      // 0x00
    unsigned char* pEnd;        // 0x08
    unsigned char* pCapacity;   // 0x10

    SecureVector_141428340(const SecureVector_141428340& other);
    ~SecureVector_141428340();

    unsigned long long size() const { return pEnd - pBegin; }
};

struct String_00000001407529B0
{
    String_00000001407529B0(const char* szText);   // 0x00000001407529B0
    char aData[0x20];
};

struct EncodingError_141428340
{
    EncodingError_141428340(const String_00000001407529B0& sMessage);   // 0x00000001413BA020
    char aData[0x30];
};

extern _ThrowInfo g_0000000141896A98;   // 0x0000000141896A98

struct HashFunction_141428340
{
    virtual unsigned long long output_length() const;
};

SecureVector_141428340 sub_0000000141428050(const SecureVector_141428340& msg, unsigned long long nOutputBits);   // 0x0000000141428050

struct RandomNumberGenerator_141428340;

struct EMSA1_141428340
{
    void* pVtbl;                        // 0x00
    HashFunction_141428340* pHash;      // 0x08

    unsigned long long hash_output_length() const { return pHash->output_length(); }
    SecureVector_141428340 encoding_of(const SecureVector_141428340& msg, unsigned long long nOutputBits,
                                       RandomNumberGenerator_141428340& rng);
};

// 0x0000000141428340
SecureVector_141428340 EMSA1_141428340::encoding_of(const SecureVector_141428340& msg, unsigned long long nOutputBits,
                                                     RandomNumberGenerator_141428340& rng)
{
    if (msg.size() != hash_output_length())
    {
        // non-original: the source is `throw Encoding_Error("...");`; the project flags have no /EH, so the throw is written out
        String_00000001407529B0 sMessage("EMSA1::encoding_of: Invalid size for input");
        EncodingError_141428340 tError(sMessage);
        _CxxThrowException(&tError, &g_0000000141896A98);
    }
    return sub_0000000141428050(msg, nOutputBits);
}
