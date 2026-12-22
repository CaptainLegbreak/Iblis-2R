// bgs::protocol::MessageId::New, as protoc wrote it in message_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/message_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::MessageId::SharedCtor() {
  _cached_size_ = 0;
  epoch_ = GOOGLE_ULONGLONG(0);
  position_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::MessageId::MessageId()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.MessageId)
}

IBLIS_SHDTOR void bgs::protocol::MessageId::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::MessageId::~MessageId() {
  // @@protoc_insertion_point(destructor:bgs.protocol.MessageId)
  SharedDtor();
}

// 0x00000001412A66F0
bgs::protocol::MessageId* bgs::protocol::MessageId::New() const {
  return new MessageId;
}
