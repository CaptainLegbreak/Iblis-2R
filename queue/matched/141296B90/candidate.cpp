// bgs::protocol::BGSMessageOptions::New, as protoc wrote it in message_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/message_options.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::BGSMessageOptions::SharedCtor() {
  _cached_size_ = 0;
  custom_select_shard_ = false;
  custom_validator_ = false;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::BGSMessageOptions::BGSMessageOptions()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.BGSMessageOptions)
}

IBLIS_SHDTOR void bgs::protocol::BGSMessageOptions::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::BGSMessageOptions::~BGSMessageOptions() {
  // @@protoc_insertion_point(destructor:bgs.protocol.BGSMessageOptions)
  SharedDtor();
}

// 0x0000000141296B90
bgs::protocol::BGSMessageOptions* bgs::protocol::BGSMessageOptions::New() const {
  return new BGSMessageOptions;
}
