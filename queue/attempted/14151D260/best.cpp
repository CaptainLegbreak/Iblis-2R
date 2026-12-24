struct String_00000001407529B0
{
    char aData[0xA0];
    String_00000001407529B0(const char* szText);   // 0x00000001407529B0
};

struct Error_00000001413BA1B0
{
    char aData[0x80];
};

void sub_00000001413BA1B0(Error_00000001413BA1B0* pError, String_00000001407529B0* pMessage, void* pDetail);   // 0x00000001413BA1B0

struct Frame_14151D260
{
    char aUnknown00[0x108];
    void* pDetail;                       // +0x108
    char aUnknown110[0xF0];
    String_00000001407529B0* pMessage;   // +0x200 (placeholder)
};

// The catch body that rethrows as a decoding error. The original is a funclet addressing the parent frame through rbp.
// 0x000000014151D260
void sub_000000014151D260(void* pException, Frame_14151D260* pFrame)
{
    String_00000001407529B0 tMessage("X.509 public key decoding");
    Error_00000001413BA1B0 tError;
    sub_00000001413BA1B0(&tError, &tMessage, pFrame->pDetail);
    throw tError;
}
