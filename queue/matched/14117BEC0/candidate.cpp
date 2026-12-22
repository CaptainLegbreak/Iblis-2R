// bgs::protocol::account::v1::SubscriberReference::IsInitialized, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014117BEC0
bool bgs::protocol::account::v1::SubscriberReference::IsInitialized() const {

  if (has_entity_id()) {
    if (!this->entity_id().IsInitialized()) return false;
  }
  return true;
}
