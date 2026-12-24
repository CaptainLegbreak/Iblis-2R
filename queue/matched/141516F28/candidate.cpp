extern "C" float _logf_special_common(float x, float y, unsigned int code, unsigned int op, const char* name);

// 0x0000000141516F28
extern "C" float _logf_special(float x, float y, unsigned int code)
{
    return _logf_special_common(x, y, code, 26, "logf");
}
