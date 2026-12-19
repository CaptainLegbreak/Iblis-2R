# 0x1402ABEC0

Tests a room cell by mode through a six-way jump table: mode 0 the plain cell test (0x1402AB0A0), modes 1, 3, 5 the other cell test (0x1402ABB10, tail call), modes 2 and 4 the 3x3 box around the cell (0x1402AB360); any other mode returns 1.

- The box is a 16-byte rect built by a constructor (centre and radius) that sets x0, x1, y0, y1 in that order; a plain struct local draws a /GS cookie and brace init gives the wrong store order.
