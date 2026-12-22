// bgs::protocol::StringFieldRestriction::Clear, as protoc wrote it in field_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/field_options.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412938C0
void bgs::protocol::StringFieldRestriction::Clear() {
  if (has_size()) {
    if (size_ != NULL) size_->::bgs::protocol::UnsignedIntRange::Clear();
  }
  exclude_.Clear();
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
