// Ported by tools/clone_port.py from the verified 0x00000001415A55E8 (_logf_special): the same code once relocations are masked.
extern "C" float _logf_special_common(float x, float y, unsigned int code, unsigned int op, const char* name);

// 0x00000001415A5530
extern "C" float sub_00000001415A5530(float x, float y, unsigned int code)
{
    return _logf_special_common(x, y, code, 26, "logf");
}
