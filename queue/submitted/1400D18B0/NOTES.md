0x1400D18B0: copies a path packet's points (up to 50) into the unit's path after its start point, re-plans when the
path type is set, and reports a new last point. The min must be written `n = packet; if (n >= room) n = room;` for the
original's `cmovl` order; the start point is its own member before a 50-point array.
