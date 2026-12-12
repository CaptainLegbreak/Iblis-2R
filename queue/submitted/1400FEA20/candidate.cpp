struct S3 { unsigned char b[3]; };
void sub_00000001400C3B00(S3* s);   // 0x00000001400C3B00

// 0x00000001400FEA20
void sub_00000001400FEA20(const S3* s)
{
    S3 t = *s;
    sub_00000001400C3B00(&t);
}
