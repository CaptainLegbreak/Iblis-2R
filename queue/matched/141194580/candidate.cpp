// bgs::protocol::presence::v1::Field::IsInitialized, as protoc wrote it in presence_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/presence_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141194580
bool bgs::protocol::presence::v1::Field::IsInitialized() const {
  if ((_has_bits_[0] & 0x00000003) != 0x00000003) return false;

  if (has_key()) {
    if (!this->key().IsInitialized()) return false;
  }
  if (has_value()) {
    if (!this->value().IsInitialized()) return false;
  }
  return true;
}
