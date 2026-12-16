// Botan's EMSA1::encoding_of (emsa1.cpp): the message must be exactly one hash output long, then it is encoded.
extern "C" __declspec(noreturn) void __stdcall _CxxThrowException(void* pObject, _ThrowInfo* pInfo);

struct SecureVector_1414B6970
{
    unsigned char* pBegin;      // 0x00
    unsigned char* pEnd;        // 0x08
    unsigned char* pCapacity;   // 0x10

    SecureVector_1414B6970(const SecureVector_1414B6970& other);
    ~SecureVector_1414B6970();

    unsigned long long size() const { return pEnd - pBegin; }
};

struct String_00000001407C3580
{
    String_00000001407C3580(const char* szText);   // 0x00000001407C3580
    char aData[0x20];
};

struct EncodingError_1414B6970
{
    EncodingError_1414B6970(const String_00000001407C3580& sMessage);   // 0x0000000141448660
    char aData[0x30];
};

extern _ThrowInfo g_0000000141985488;   // 0x0000000141985488

struct HashFunction_1414B6970
{
    virtual unsigned long long output_length() const;
};

SecureVector_1414B6970 sub_00000001414B6680(const SecureVector_1414B6970& msg, unsigned long long nOutputBits);   // 0x00000001414B6680

struct RandomNumberGenerator_1414B6970;

struct EMSA1_1414B6970
{
    void* pVtbl;                        // 0x00
    HashFunction_1414B6970* pHash;      // 0x08

    unsigned long long hash_output_length() const { return pHash->output_length(); }
    SecureVector_1414B6970 encoding_of(const SecureVector_1414B6970& msg, unsigned long long nOutputBits,
                                       RandomNumberGenerator_1414B6970& rng);
};

// 0x00000001414B6970
SecureVector_1414B6970 EMSA1_1414B6970::encoding_of(const SecureVector_1414B6970& msg, unsigned long long nOutputBits,
                                                     RandomNumberGenerator_1414B6970& rng)
{
    if (msg.size() != hash_output_length())
    {
        // non-original: the source is `throw Encoding_Error("...");`; the project flags have no /EH, so the throw is written out
        String_00000001407C3580 sMessage("EMSA1::encoding_of: Invalid size for input");
        EncodingError_1414B6970 tError(sMessage);
        _CxxThrowException(&tError, &g_0000000141985488);
    }
    return sub_00000001414B6680(msg, nOutputBits);
}
