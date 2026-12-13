struct String_00000001407C3580
{
    char aData[0xA0];
    String_00000001407C3580(const char* szText);   // 0x00000001407C3580
};

struct Error_00000001414487F0
{
    char aData[0x80];
};

void sub_00000001414487F0(Error_00000001414487F0* pError, String_00000001407C3580* pMessage, void* pDetail);   // 0x00000001414487F0

struct Frame_1415AB950
{
    char aUnknown00[0x108];
    void* pDetail;                       // +0x108
    char aUnknown110[0xF0];
    String_00000001407C3580* pMessage;   // +0x200 (placeholder)
};

// The catch body that rethrows as a decoding error. The original is a funclet addressing the parent frame through rbp.
// 0x00000001415AB950
void sub_00000001415AB950(void* pException, Frame_1415AB950* pFrame)
{
    String_00000001407C3580 tMessage("X.509 public key decoding");
    Error_00000001414487F0 tError;
    sub_00000001414487F0(&tError, &tMessage, pFrame->pDetail);
    throw tError;
}
