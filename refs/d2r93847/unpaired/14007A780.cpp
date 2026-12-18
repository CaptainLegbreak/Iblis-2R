// 0x000000014007A780  (D2R-only)
// Waits while the flag at 0x142A232D0 is set: sleeps 1,000,000,000 (0x14122B440) and polls (0x14007A560) each
// round. Written from the disassembly; the flag is re-read as a byte each round (movzx/test), as a volatile (or
// std::atomic<bool>) load is.

extern volatile bool g_0000000142A232D0;   // 0x0000000142A232D0

void sub_000000014122B440(int nValue);   // 0x000000014122B440
void sub_000000014007A560();   // 0x000000014007A560

// 0x000000014007A780
void sub_000000014007A780()
{
    while (g_0000000142A232D0)
    {
        sub_000000014122B440(1000000000);
        sub_000000014007A560();
    }
}
