// bgs::protocol::channel::v2::PublicChannelType::~PublicChannelType, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::channel::v2::PublicChannelType::SharedDtor() {
  if (name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete name_;
  }
  if (identity_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete identity_;
  }
  if (this != default_instance_) {
    delete type_;
  }
}

IBLIS_DTOR bgs::protocol::channel::v2::PublicChannelType::~PublicChannelType() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v2.PublicChannelType)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::channel::v2::PublicChannelType::PublicChannelType() {}

// 0x00000001411A14C0 thunk vdtor:bgs::protocol::channel::v2::PublicChannelType
