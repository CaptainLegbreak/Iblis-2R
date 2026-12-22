// bgs::protocol::channel::v2::CreateChannelServerOptions::~CreateChannelServerOptions, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/server/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::channel::v2::CreateChannelServerOptions::SharedDtor() {
  if (name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete name_;
  }
  if (collection_id_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete collection_id_;
  }
  if (this != default_instance_) {
    delete type_;
  }
}

IBLIS_DTOR bgs::protocol::channel::v2::CreateChannelServerOptions::~CreateChannelServerOptions() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v2.CreateChannelServerOptions)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::channel::v2::CreateChannelServerOptions::CreateChannelServerOptions() {}

// 0x00000001412B9F40 thunk vdtor:bgs::protocol::channel::v2::CreateChannelServerOptions
