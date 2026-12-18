struct sub_0000000141B80F00_String;

void sub_0000000141B6CC10(sub_0000000141B80F00_String* pResult, const char* szFormat, const char* szValue);   // 0x0000000141B6CC10
extern const char* g_0000000142A1AE78;   // 0x0000000142A1AE78

// 0x0000000141B80F00
sub_0000000141B80F00_String* sub_0000000141B80F00(sub_0000000141B80F00_String* pResult)
{
    sub_0000000141B6CC10(pResult, "telemetry-sdk-cpp/%s", g_0000000142A1AE78);
    return pResult;
}
