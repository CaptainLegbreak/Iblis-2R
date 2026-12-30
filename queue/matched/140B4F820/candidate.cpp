// The two stages of a UTF-16 reader, held in one word between calls.
struct State_BC9CC0
{
    unsigned int value : 24;                // bits 0 to 23
    unsigned int phase : 2;                 // bits 24 and 25
    unsigned int reserved : 2;              // bits 26 and 27
    unsigned int remaining : 2;             // bits 28 and 29
    unsigned int high : 2;                  // bits 30 and 31
};

__forceinline bool IsNoncharacter(unsigned int code)
{
    return code < 0x110000 && ((code & 0xFFFE) == 0xFFFE || code - 0xFDD0 <= 0x1F);
}

// Reads one UTF-16 unit: 0 with a code point in *out, 1 after the first half of a pair, 3 when the unit isn't valid.
// 0x0000000140B4F820
int sub_0000000140B4F820(unsigned short code, unsigned int* out, State_BC9CC0* state)
{
    switch (state->reserved)
    {
    case 0:{
        if ((unsigned short)(code & 0xF800) != 0xD800)
        {
            if (IsNoncharacter(code))
                return 3;
            *out = code;
            return 0;
        }
        if ((unsigned short)(code & 0xFC00) == 0xDC00)
            return 3;
        state->value = (code & 0x3FF) + 0x40;
        state->remaining = 1;
        state->reserved = 1;
        return 1;
    }
    case 1:{
        state->remaining = 0;
        state->reserved = 0;
        if ((unsigned short)(code & 0xFC00) != 0xDC00)
            return 3;
        const unsigned int nCode = (state->value << 10) | (code & 0x3FF);
        if (IsNoncharacter(nCode))
            return 3;
        State_BC9CC0 tState = *state;
        *out = nCode;
        tState.value = nCode;
        *state = tState;
        return 0;
    }
    }
    return 3;
}
