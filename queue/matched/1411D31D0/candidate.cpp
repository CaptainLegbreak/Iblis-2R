// bgs::protocol::friends::v2::client::UserDescription::~UserDescription, as protoc wrote it in friends_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/friends_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::friends::v2::client::UserDescription::SharedDtor() {
  if (battle_tag_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete battle_tag_;
  }
  if (full_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete full_name_;
  }
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::friends::v2::client::UserDescription::~UserDescription() {
  // @@protoc_insertion_point(destructor:bgs.protocol.friends.v2.client.UserDescription)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::friends::v2::client::UserDescription::UserDescription() {}

// 0x00000001411D31D0 thunk vdtor:bgs::protocol::friends::v2::client::UserDescription
