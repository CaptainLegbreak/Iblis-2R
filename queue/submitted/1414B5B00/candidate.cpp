// Botan's EMSA_PKCS1v15::encoding_of (emsa_pkcs1.cpp): the message must be exactly one hash output long, then it is encoded
// with the hash's id.
extern "C" __declspec(noreturn) void __stdcall _CxxThrowException(void* pObject, _ThrowInfo* pInfo);

struct SecureVector_1414B5B00
{
    unsigned char* pBegin;      // 0x00
    unsigned char* pEnd;        // 0x08
    unsigned char* pCapacity;   // 0x10

    SecureVector_1414B5B00(const SecureVector_1414B5B00& other);
    ~SecureVector_1414B5B00();

    unsigned long long size() const { return pEnd - pBegin; }
};

struct String_00000001407C3580
{
    String_00000001407C3580(const char* szText);   // 0x00000001407C3580
    char aData[0x20];
};

struct EncodingError_1414B5B00
{
    EncodingError_1414B5B00(const String_00000001407C3580& sMessage);   // 0x0000000141448660
    char aData[0x30];
};

extern _ThrowInfo g_0000000141985488;   // 0x0000000141985488

struct HashFunction_1414B5B00
{
    virtual unsigned long long output_length() const;
};

SecureVector_1414B5B00 sub_00000001414B5900(const SecureVector_1414B5B00& msg, unsigned long long nOutputBits,
                                              const unsigned char* pHashId, unsigned long long nHashIdSize);   // 0x00000001414B5900

struct RandomNumberGenerator_1414B5B00;

struct EMSA3_1414B5B00
{
    void* pVtbl;                        // 0x00
    HashFunction_1414B5B00* pHash;      // 0x08
    unsigned char* pHashId;             // 0x10
    unsigned char* pHashIdEnd;          // 0x18

    unsigned long long hash_output_length() const { return pHash->output_length(); }
    SecureVector_1414B5B00 encoding_of(const SecureVector_1414B5B00& msg, unsigned long long nOutputBits,
                                       RandomNumberGenerator_1414B5B00& rng);
};

// 0x00000001414B5B00
SecureVector_1414B5B00 EMSA3_1414B5B00::encoding_of(const SecureVector_1414B5B00& msg, unsigned long long nOutputBits,
                                                     RandomNumberGenerator_1414B5B00& rng)
{
    if (msg.size() != hash_output_length())
    {
        // non-original: the source is `throw Encoding_Error("...");`; the project flags have no /EH, so the throw is written out
        String_00000001407C3580 sMessage("EMSA_PKCS1v15::encoding_of: Bad input length");
        EncodingError_1414B5B00 tError(sMessage);
        _CxxThrowException(&tError, &g_0000000141985488);
    }
    return sub_00000001414B5900(msg, nOutputBits, pHashId, pHashIdEnd - pHashId);
}
