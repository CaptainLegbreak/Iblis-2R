// FreeType's CFF real-number operand parser (cffparse.c), with FT_DivFix (ftcalc.c) inlined.

typedef unsigned char FT_Byte;
typedef int FT_Int;
typedef unsigned int FT_UInt;
typedef long FT_Long;
typedef unsigned long FT_ULong;
typedef long FT_Fixed;
typedef unsigned long long FT_UInt64;

// power_tens: 1, 10, ..., 1000000000
extern const FT_Long g_000000014157C368[10];   // 0x000000014157C368

#define FT_MOVE_SIGN(x_unsigned, x, s) \
    do                                   \
    {                                    \
        if (x < 0)                       \
        {                                \
            x_unsigned = 0U - (x_unsigned); \
            s = -s;                      \
        }                                \
    } while (0)

#define NEG_LONG(a) (FT_Long)(0UL - (FT_ULong)(a))

static __forceinline FT_Long FT_DivFix(FT_Long a_, FT_Long b_)
{
    FT_Int s = 1;
    FT_UInt64 a, b, q;
    FT_Long q_;

    a = (FT_UInt64)a_;
    b = (FT_UInt64)b_;

    FT_MOVE_SIGN(a, a_, s);
    FT_MOVE_SIGN(b, b_, s);

    q = b > 0 ? ((a << 16) + (b >> 1)) / b : 0x7FFFFFFFUL;

    q_ = (FT_Long)q;

    return s < 0 ? NEG_LONG(q_) : q_;
}

// 0x000000014096A8E0
FT_Fixed cff_parse_real(FT_Byte* start, FT_Byte* limit, FT_Long power_ten, FT_Long* scaling)
{
    FT_Byte* p = start;
    FT_Int nib;
    FT_UInt phase;

    FT_Long result, number, exponent;
    FT_Int sign = 0, exponent_sign = 0, have_overflow = 0;
    FT_Long exponent_add, integer_length, fraction_length;

    if (scaling)
        *scaling = 0;

    result = 0;

    number = 0;
    exponent = 0;

    exponent_add = 0;
    integer_length = 0;
    fraction_length = 0;

    phase = 4;

    for (;;)
    {
        if (phase)
        {
            p++;

            if (p >= limit)
                goto Bad;
        }

        nib = (FT_Int)(p[0] >> phase) & 0xF;
        phase = 4 - phase;

        if (nib == 0xE)
            sign = 1;
        else if (nib > 9)
            break;
        else
        {
            if (number >= 0xCCCCCCCL)
                exponent_add++;
            else if (nib || number)
            {
                integer_length++;
                number = number * 10 + nib;
            }
        }
    }

    if (nib == 0xA)
        for (;;)
        {
            if (phase)
            {
                p++;

                if (p >= limit)
                    goto Bad;
            }

            nib = (p[0] >> phase) & 0xF;
            phase = 4 - phase;
            if (nib >= 10)
                break;

            if (!nib && !number)
                exponent_add--;
            else if (number < 0xCCCCCCCL && fraction_length < 9)
            {
                fraction_length++;
                number = number * 10 + nib;
            }
        }

    if (nib == 12)
    {
        exponent_sign = 1;
        nib = 11;
    }

    if (nib == 11)
    {
        for (;;)
        {
            if (phase)
            {
                p++;

                if (p >= limit)
                    goto Bad;
            }

            nib = (p[0] >> phase) & 0xF;
            phase = 4 - phase;
            if (nib >= 10)
                break;

            if (exponent > 1000)
                have_overflow = 1;
            else
                exponent = exponent * 10 + nib;
        }

        if (exponent_sign)
            exponent = -exponent;
    }

    if (!number)
        goto Exit;

    if (have_overflow)
    {
        if (exponent_sign)
            goto Underflow;
        else
            goto Overflow;
    }

    exponent = (FT_Long)((FT_ULong)exponent + (FT_ULong)(power_ten + exponent_add));

    if (scaling)
    {
        fraction_length += integer_length;
        exponent += integer_length;

        if (fraction_length <= 5)
        {
            if (number > 0x7FFFL)
            {
                result = FT_DivFix(number, 10);
                *scaling = exponent - fraction_length + 1;
            }
            else
            {
                if (exponent > 0)
                {
                    FT_Long new_fraction_length, shift;

                    new_fraction_length = exponent < 5 ? exponent : 5;
                    shift = new_fraction_length - fraction_length;

                    if (shift > 0)
                    {
                        exponent -= new_fraction_length;
                        number *= g_000000014157C368[shift];
                        if (number > 0x7FFFL)
                        {
                            number /= 10;
                            exponent += 1;
                        }
                    }
                    else
                        exponent -= fraction_length;
                }
                else
                    exponent -= fraction_length;

                result = (FT_Long)((FT_ULong)number << 16);
                *scaling = exponent;
            }
        }
        else
        {
            if ((number / g_000000014157C368[fraction_length - 5]) > 0x7FFFL)
            {
                result = FT_DivFix(number, g_000000014157C368[fraction_length - 4]);
                *scaling = exponent - 4;
            }
            else
            {
                result = FT_DivFix(number, g_000000014157C368[fraction_length - 5]);
                *scaling = exponent - 5;
            }
        }
    }
    else
    {
        integer_length += exponent;
        fraction_length -= exponent;

        if (integer_length > 5)
            goto Overflow;
        if (integer_length < -5)
            goto Underflow;

        if (integer_length < 0)
        {
            number /= g_000000014157C368[-integer_length];
            fraction_length += integer_length;
        }

        if (fraction_length == 10)
        {
            number /= 10;
            fraction_length -= 1;
        }

        if (fraction_length > 0)
        {
            if ((number / g_000000014157C368[fraction_length]) > 0x7FFFL)
                goto Exit;

            result = FT_DivFix(number, g_000000014157C368[fraction_length]);
        }
        else
        {
            number *= g_000000014157C368[-fraction_length];

            if (number > 0x7FFFL)
                goto Overflow;

            result = (FT_Long)((FT_ULong)number << 16);
        }
    }

Exit:
    if (sign)
        result = -result;

    return result;

Overflow:
    result = 0x7FFFFFFFL;
    goto Exit;

Underflow:
    result = 0;
    goto Exit;

Bad:
    result = 0;
    goto Exit;
}
