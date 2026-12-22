// bgs::protocol::channel::v1::ListChannelsOptions::~ListChannelsOptions, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::channel::v1::ListChannelsOptions::SharedDtor() {
  if (name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete name_;
  }
  if (channel_type_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete channel_type_;
  }
  if (this != default_instance_) {
    delete attribute_filter_;
  }
}

IBLIS_DTOR bgs::protocol::channel::v1::ListChannelsOptions::~ListChannelsOptions() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v1.ListChannelsOptions)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::channel::v1::ListChannelsOptions::ListChannelsOptions() {}

// 0x0000000141298BF0 thunk vdtor:bgs::protocol::channel::v1::ListChannelsOptions
