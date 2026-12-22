// bgs::protocol::UnsignedFieldRestriction::Clear, as protoc wrote it in field_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/field_options.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141292A20
void bgs::protocol::UnsignedFieldRestriction::Clear() {
  if (has_limits()) {
    if (limits_ != NULL) limits_->::bgs::protocol::UnsignedIntRange::Clear();
  }
  exclude_.Clear();
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
