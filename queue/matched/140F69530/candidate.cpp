struct sub_0000000140F69530_Value
{
    float x;
    float y;
};

class sub_0000000140F69530_Owner
{
public:
    sub_0000000140F69530_Value GetValue();

    char m_pad[0x20];
    sub_0000000140F69530_Value m_value;
};

// 0x0000000140F69530
sub_0000000140F69530_Value sub_0000000140F69530_Owner::GetValue()
{
    return m_value;
}
