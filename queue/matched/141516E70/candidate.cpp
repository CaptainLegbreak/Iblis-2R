// Ported by tools/clone_port.py from the verified 0x0000000141516F28 (_logf_special): the same code once relocations are masked.
extern "C" float _log_special_common(float x, float y, unsigned int code, unsigned int op, const char* name);

// 0x0000000141516E70
extern "C" float sub_0000000141516E70(float x, float y, unsigned int code)
{
    return _log_special_common(x, y, code, 26, "log");
}
