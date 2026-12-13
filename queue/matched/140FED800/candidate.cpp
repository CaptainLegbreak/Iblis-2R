struct sub_0000000140FED800_Value
{
    float x;
    float y;
};

class sub_0000000140FED800_Owner
{
public:
    sub_0000000140FED800_Value GetValue();

    char m_pad[0x20];
    sub_0000000140FED800_Value m_value;
};

// 0x0000000140FED800
sub_0000000140FED800_Value sub_0000000140FED800_Owner::GetValue()
{
    return m_value;
}
