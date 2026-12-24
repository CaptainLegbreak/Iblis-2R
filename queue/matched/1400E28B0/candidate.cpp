struct S3 { unsigned char b[3]; };
void sub_00000001400AC640(S3* s);   // 0x00000001400AC640

// 0x00000001400E28B0
void sub_00000001400E28B0(const S3* s)
{
    S3 t = *s;
    sub_00000001400AC640(&t);
}
