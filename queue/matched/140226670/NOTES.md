# 0x140226670

Answers the target's request (switch: 0 accept, 3 decline, 0xFF leave through vtable slot 0xC8), sending packet 0x63 with the answer code via 0x140149590, then plays the target's sound (0x1400C34C0 -> 0x14010F530). Matches; modelled on 0x140226610.
