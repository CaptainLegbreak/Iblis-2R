# 0x1405DFBB0

One update pass, skipped when already running (atomic flag 0x141D39C99 exchanged to 1, cleared with an exchange at the end): calls 0x1405DCDB0 and 0x1405DD000, then under the SRW lock 0x141E07690 calls 0x1405DC030 for each entry of the shared vector 0x141D39D20 with a zeroed 16-byte result, then calls slot 12 (+0x60) of the service from 0x1405DAED0 (LockedPtr_1405DBAD0, as in 0x1405DBAD0). Returns true when it ran.

The 16-byte result needs an inline constructor that zeroes both fields to get movdqu; aggregate {} init gives movups.
