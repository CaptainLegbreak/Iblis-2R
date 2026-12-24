// Botan's EMSA_PKCS1v15::encoding_of (emsa_pkcs1.cpp): the message must be exactly one hash output long, then it is encoded
// with the hash's id.
extern "C" __declspec(noreturn) void __stdcall _CxxThrowException(void* pObject, _ThrowInfo* pInfo);

struct SecureVector_1414274D0
{
    unsigned char* pBegin;      // 0x00
    unsigned char* pEnd;        // 0x08
    unsigned char* pCapacity;   // 0x10

    SecureVector_1414274D0(const SecureVector_1414274D0& other);
    ~SecureVector_1414274D0();

    unsigned long long size() const { return pEnd - pBegin; }
};

struct String_00000001407529B0
{
    String_00000001407529B0(const char* szText);   // 0x00000001407529B0
    char aData[0x20];
};

struct EncodingError_1414274D0
{
    EncodingError_1414274D0(const String_00000001407529B0& sMessage);   // 0x00000001413BA020
    char aData[0x30];
};

extern _ThrowInfo g_0000000141896A98;   // 0x0000000141896A98

struct HashFunction_1414274D0
{
    virtual unsigned long long output_length() const;
};

SecureVector_1414274D0 sub_00000001414272D0(const SecureVector_1414274D0& msg, unsigned long long nOutputBits,
                                              const unsigned char* pHashId, unsigned long long nHashIdSize);   // 0x00000001414272D0

struct RandomNumberGenerator_1414274D0;

struct EMSA3_1414274D0
{
    void* pVtbl;                        // 0x00
    HashFunction_1414274D0* pHash;      // 0x08
    unsigned char* pHashId;             // 0x10
    unsigned char* pHashIdEnd;          // 0x18

    unsigned long long hash_output_length() const { return pHash->output_length(); }
    SecureVector_1414274D0 encoding_of(const SecureVector_1414274D0& msg, unsigned long long nOutputBits,
                                       RandomNumberGenerator_1414274D0& rng);
};

// 0x00000001414274D0
SecureVector_1414274D0 EMSA3_1414274D0::encoding_of(const SecureVector_1414274D0& msg, unsigned long long nOutputBits,
                                                     RandomNumberGenerator_1414274D0& rng)
{
    if (msg.size() != hash_output_length())
    {
        // non-original: the source is `throw Encoding_Error("...");`; the project flags have no /EH, so the throw is written out
        String_00000001407529B0 sMessage("EMSA_PKCS1v15::encoding_of: Bad input length");
        EncodingError_1414274D0 tError(sMessage);
        _CxxThrowException(&tError, &g_0000000141896A98);
    }
    return sub_00000001414272D0(msg, nOutputBits, pHashId, pHashIdEnd - pHashId);
}
