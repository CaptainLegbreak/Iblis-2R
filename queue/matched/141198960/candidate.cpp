// bgs::protocol::Variant::IsInitialized, as protoc wrote it in attribute_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/attribute_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141198960
bool bgs::protocol::Variant::IsInitialized() const {

  if (has_entity_id_value()) {
    if (!this->entity_id_value().IsInitialized()) return false;
  }
  return true;
}
