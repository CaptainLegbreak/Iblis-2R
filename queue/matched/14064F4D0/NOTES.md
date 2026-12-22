# 0x14064F4D0

One update pass, skipped when already running (atomic flag 0x141E28F19 exchanged to 1, cleared with an exchange at the end): calls 0x14064C6D0 and 0x14064C920, then under the SRW lock 0x141EF68F8 calls 0x14064B7E0 for each entry of the shared vector 0x141E28FA0 with a zeroed 16-byte result, then calls slot 12 (+0x60) of the service from 0x14064A880 (LockedPtr_14064B280, as in 0x14064B280). Returns true when it ran.

The 16-byte result needs an inline constructor that zeroes both fields to get movdqu; aggregate {} init gives movups.
